param(
    [ValidateSet(
        'None',
        'AfterBackup',
        'AfterPins',
        'AfterDesktop',
        'AfterNeutralApps',
        'DuringCapture',
        'AfterCapture'
    )]
    [string]$FaultStage = 'None'
)

$ErrorActionPreference = 'Stop'
$script:cleanContext = $null
$script:cleanNeedsRestore = $false
$script:settingsNeedRestore = $false
$script:systemAnimationNeedsRestore = $false
$script:systemAnimationOriginal = $true
$script:cursorNeedsRestore = $false
$script:originalCursorPosition = $null
$script:captureWindow = $null
$script:captureShell = $null

trap {
    $failureText = $_ | Out-String
    $cleanupMessages = [Collections.Generic.List[string]]::new()
    if ($script:captureWindow) {
        try {
            $script:captureWindow.Close()
            $script:captureWindow = $null
        }
        catch {
            $cleanupMessages.Add(
                "Capture window close failed: $($_.Exception.Message)")
        }
    }
    if ($script:captureShell) {
        try {
            $script:captureShell.UndoMinimizeALL()
            [void][Runtime.InteropServices.Marshal]::FinalReleaseComObject(
                $script:captureShell)
            $script:captureShell = $null
        }
        catch {
            $cleanupMessages.Add(
                "Desktop restore failed: $($_.Exception.Message)")
        }
    }
    if ($script:cursorNeedsRestore) {
        try {
            [Windows.Forms.Cursor]::Position =
                $script:originalCursorPosition
            $script:cursorNeedsRestore = $false
        }
        catch {
            $cleanupMessages.Add(
                "Cursor restore failed: $($_.Exception.Message)")
        }
    }
    if ($script:systemAnimationNeedsRestore -and
        (Get-Command Set-ShowcaseSystemAnimationEnabled `
            -ErrorAction SilentlyContinue)) {
        try {
            Set-ShowcaseSystemAnimationEnabled `
                -Enabled $script:systemAnimationOriginal
            $script:systemAnimationNeedsRestore = $false
            $cleanupMessages.Add('System animation restored after failure')
        }
        catch {
            $cleanupMessages.Add(
                "System animation restore failed: $($_.Exception.Message)")
        }
    }
    if ($script:settingsNeedRestore -and
        (Get-Command Restore-Settings -ErrorAction SilentlyContinue)) {
        try {
            Restore-Settings
            $script:settingsNeedRestore = $false
            $cleanupMessages.Add('Preset settings restored after failure')
        }
        catch {
            $cleanupMessages.Add(
                "Preset settings restore failed: $($_.Exception.Message)")
        }
    }
    if ($script:cleanNeedsRestore -and $script:cleanContext -and
        (Get-Command Restore-ShowcaseCleanEnvironment `
            -ErrorAction SilentlyContinue)) {
        try {
            Restore-ShowcaseCleanEnvironment `
                -Context $script:cleanContext
            $proof = Test-ShowcaseCleanEnvironmentRestored `
                -Context $script:cleanContext
            $script:cleanNeedsRestore = $false
            $cleanupMessages.Add(
                "Clean environment restored: " + $proof.BackupRoot)
        }
        catch {
            $cleanupMessages.Add(
                "Clean environment restore failed: " +
                $_.Exception.Message)
        }
    }
    Write-Error (
        (@($failureText.TrimEnd()) + $cleanupMessages) -join
            [Environment]::NewLine
    )
    [Environment]::Exit(1)
}

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole(
        [Security.Principal.WindowsBuiltInRole]::Administrator)) {
    $nativePowerShell =
        "$env:windir\System32\WindowsPowerShell\v1.0\powershell.exe"
    $arguments = @(
        '-NoProfile',
        '-ExecutionPolicy', 'Bypass',
        '-File', "`"$PSCommandPath`"",
        '-FaultStage', $FaultStage
    )
    $elevated = Start-Process -FilePath $nativePowerShell -Verb RunAs `
        -WindowStyle Hidden -PassThru -Wait -ArgumentList $arguments
    exit $elevated.ExitCode
}

. (Join-Path $PSScriptRoot 'showcase-capture-support.ps1')
. (Join-Path $PSScriptRoot 'showcase-clean-environment.ps1')
. (Join-Path $PSScriptRoot 'always-preset-capture-support.ps1')

Add-Type -AssemblyName PresentationFramework
Add-Type -AssemblyName System.Drawing
Add-Type -AssemblyName System.Windows.Forms

if (-not ('AdaptiveAlwaysPresetCaptureNative' -as [type])) {
    Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class AdaptiveAlwaysPresetCaptureNative {
    [DllImport("user32.dll")]
    public static extern bool SetProcessDPIAware();

    [DllImport("user32.dll")]
    public static extern bool SetForegroundWindow(IntPtr window);

    [DllImport("user32.dll")]
    public static extern void NotifyWinEvent(
        uint eventId,
        IntPtr window,
        int objectId,
        int childId);
}
'@
}

[AdaptiveAlwaysPresetCaptureNative]::SetProcessDPIAware() | Out-Null

$workspace = Split-Path -Parent $PSScriptRoot
$runtimeLog = 'C:\tmp\adaptive-taskbar-morph-runtime.log'
$registryPath =
    'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine\Mods' +
    '\local@adaptive-taskbar-morph'
$settingsPath = "$registryPath\Settings"
$sceneKeys = @(
    'scenes.desktop',
    'scenes.windowed',
    'scenes.maximized'
)
$captureMatrix = @(Get-AlwaysPresetCaptureMatrix -Workspace $workspace)
$stagingRoot = Join-Path $workspace (
    '.local\capture-staging\always-presets-' +
    [Guid]::NewGuid().ToString('N')
)
New-Item -ItemType Directory -Path $stagingRoot -Force | Out-Null

function Set-RegistryString([string]$Name, [string]$Value) {
    New-ItemProperty -LiteralPath $settingsPath -Name $Name `
        -PropertyType String -Value $Value -Force | Out-Null
}

function Set-RegistryDword([string]$Name, [int]$Value) {
    New-ItemProperty -LiteralPath $settingsPath -Name $Name `
        -PropertyType DWord -Value $Value -Force | Out-Null
}

function Notify-SettingsChanged {
    $registry = Get-ItemProperty -LiteralPath $registryPath
    $current = [int64]$registry.SettingsChangeTime
    $now = [DateTimeOffset]::UtcNow.ToUnixTimeSeconds()
    $next = [Math]::Max($now, $current + 1)
    New-ItemProperty -LiteralPath $registryPath `
        -Name 'SettingsChangeTime' -PropertyType DWord `
        -Value ([int]$next) -Force | Out-Null
}

function Set-AllScenes([string]$Mode) {
    foreach ($sceneKey in $sceneKeys) {
        Set-RegistryString $sceneKey $Mode
    }
    Notify-SettingsChanged
}

function Get-LogLineCount {
    if (Test-Path -LiteralPath $runtimeLog) {
        return @(Get-Content -LiteralPath $runtimeLog).Count
    }
    return 0
}

function Wait-CaptureUi([int]$Milliseconds) {
    $stopwatch = [Diagnostics.Stopwatch]::StartNew()
    while ($stopwatch.ElapsedMilliseconds -lt $Milliseconds) {
        [Windows.Forms.Application]::DoEvents()
        if ($script:captureWindow) {
            $script:captureWindow.Dispatcher.Invoke(
                [Action]{},
                [Windows.Threading.DispatcherPriority]::Render)
        }
        Start-Sleep -Milliseconds 25
    }
}

function New-CaptureBrush([string[]]$Colors) {
    $brush = [Windows.Media.LinearGradientBrush]::new()
    $brush.StartPoint = [Windows.Point]::new(0, 0.5)
    $brush.EndPoint = [Windows.Point]::new(1, 0.5)
    for ($index = 0; $index -lt $Colors.Count; $index++) {
        $color =
            [Windows.Media.ColorConverter]::ConvertFromString(
                $Colors[$index])
        $offset = $index / [Math]::Max(1, $Colors.Count - 1)
        $brush.GradientStops.Add(
            [Windows.Media.GradientStop]::new($color, $offset))
    }
    return $brush
}

function Set-CapturePalette([string[]]$Colors, [string]$Label) {
    $script:captureGrid.Background = New-CaptureBrush $Colors
    $script:captureLabel.Text = $Label
    if ($script:captureWindow.IsVisible) {
        $handle = [Windows.Interop.WindowInteropHelper]::new(
            $script:captureWindow).Handle
        [AdaptiveAlwaysPresetCaptureNative]::NotifyWinEvent(
            0x0003, $handle, 0, 0)
    }
}

function Save-TaskbarCapture(
    [string]$PresetSlug,
    [string]$SceneName
) {
    $bounds = [Windows.Forms.Screen]::PrimaryScreen.Bounds
    $captureHeight = [Math]::Min(240, $bounds.Height)
    $bitmap = [Drawing.Bitmap]::new(
        $bounds.Width,
        $captureHeight,
        [Drawing.Imaging.PixelFormat]::Format24bppRgb)
    $graphics = [Drawing.Graphics]::FromImage($bitmap)
    try {
        $graphics.CopyFromScreen(
            $bounds.Left,
            $bounds.Bottom - $captureHeight,
            0,
            0,
            $bitmap.Size)
        $directory = Join-Path $stagingRoot $PresetSlug
        New-Item -ItemType Directory -Path $directory -Force |
            Out-Null
        $path = Join-Path $directory "$SceneName.png"
        $bitmap.Save($path, [Drawing.Imaging.ImageFormat]::Png)
        return $path
    }
    finally {
        $graphics.Dispose()
        $bitmap.Dispose()
    }
}

if (-not (Test-Path -LiteralPath $settingsPath)) {
    throw 'Adaptive Taskbar Morph settings are not installed'
}

$settingNames = @(
    'preset',
    'scenes.desktop',
    'scenes.windowed',
    'scenes.maximized',
    'fullBarAppearance.colorMode',
    'fullBarAppearance.adaptiveStrength',
    'advanced.debugLogging'
)
$original = @{}
$installedSettings = Get-ItemProperty -LiteralPath $settingsPath
foreach ($settingName in $settingNames) {
    $original[$settingName] = $installedSettings.$settingName
}

function Restore-Settings {
    Set-RegistryString 'preset' $original['preset']
    foreach ($sceneKey in $sceneKeys) {
        Set-RegistryString $sceneKey $original[$sceneKey]
    }
    Set-RegistryString 'fullBarAppearance.colorMode' `
        $original['fullBarAppearance.colorMode']
    Set-RegistryDword 'fullBarAppearance.adaptiveStrength' `
        ([int]$original['fullBarAppearance.adaptiveStrength'])
    Set-RegistryDword 'advanced.debugLogging' `
        ([int]$original['advanced.debugLogging'])
    Notify-SettingsChanged
}

$script:cleanContext =
    New-ShowcaseCleanEnvironmentContext -Workspace $workspace
$script:cleanNeedsRestore = $true
$environmentFaultStage = if (
    $FaultStage -in @('DuringCapture', 'AfterCapture')
) {
    'None'
}
else {
    $FaultStage
}
Enter-ShowcaseCleanEnvironment `
    -Context $script:cleanContext `
    -FaultStage $environmentFaultStage

$remainingPinnedShortcuts = @(
    Get-ChildItem -LiteralPath $script:cleanContext.PinnedDirectory `
        -Filter '*.lnk' |
        Select-Object -ExpandProperty Name
)
$unexpectedPinnedShortcuts = @(
    $remainingPinnedShortcuts |
        Where-Object { $_ -ne 'File Explorer.lnk' }
)
if ($unexpectedPinnedShortcuts.Count -gt 0) {
    throw (
        'Unexpected pinned shortcuts in clean capture: ' +
        ($unexpectedPinnedShortcuts -join ', ')
    )
}

$script:settingsNeedRestore = $true
Set-RegistryString 'fullBarAppearance.colorMode' 'adaptive'
Set-RegistryDword 'fullBarAppearance.adaptiveStrength' 65
Set-RegistryDword 'advanced.debugLogging' 1
Notify-SettingsChanged

$screenBounds = [Windows.Forms.Screen]::PrimaryScreen.Bounds
$workArea = [Windows.SystemParameters]::WorkArea
function New-PresetCaptureWindow {
    $window = [Windows.Window]::new()
    $window.Title = 'Adaptive Taskbar Morph preset capture'
    $window.Width = 1120
    $window.Height = 620
    $window.WindowStartupLocation =
        [Windows.WindowStartupLocation]::Manual
    $window.Left = $workArea.Left +
        [Math]::Max(0, ($workArea.Width - $window.Width) / 2)
    $window.Top = [Math]::Max(
        $workArea.Top,
        $workArea.Bottom - $window.Height - 24)
    $window.ShowInTaskbar = $false
    $window.WindowStyle =
        [Windows.WindowStyle]::SingleBorderWindow
    $window.ResizeMode = [Windows.ResizeMode]::CanResize

    $grid = [Windows.Controls.Grid]::new()
    $label = [Windows.Controls.TextBlock]::new()
    $label.Foreground =
        [Windows.Media.BrushConverter]::new().ConvertFromString(
            '#F4F8FF')
    $label.FontFamily =
        [Windows.Media.FontFamily]::new('Segoe UI Semibold')
    $label.FontSize = 34
    $label.HorizontalAlignment =
        [Windows.HorizontalAlignment]::Center
    $label.VerticalAlignment =
        [Windows.VerticalAlignment]::Bottom
    $label.Margin = [Windows.Thickness]::new(0, 0, 0, 40)
    $label.Opacity = 0.92
    $grid.Children.Add($label) | Out-Null
    $window.Content = $grid
    $script:captureWindow = $window
    $script:captureGrid = $grid
    $script:captureLabel = $label
    return $window
}

$script:originalCursorPosition = [Windows.Forms.Cursor]::Position
$script:cursorNeedsRestore = $true
[Windows.Forms.Cursor]::Position = [Drawing.Point]::new(
    $screenBounds.Right - 16,
    $screenBounds.Top + 16)

$script:systemAnimationOriginal =
    Get-ShowcaseSystemAnimationEnabled
$script:systemAnimationNeedsRestore = $true
Set-ShowcaseSystemAnimationEnabled -Enabled $false

$script:captureShell = New-Object -ComObject Shell.Application
$script:captureShell.MinimizeAll()
Wait-CaptureUi 1000

$runtimeEvidence = @{}
$captures = [Collections.Generic.List[string]]::new()
foreach ($preset in $captureMatrix) {
    $presetLogStart = Get-LogLineCount
    Set-AllScenes $preset.Mode
    Wait-CaptureUi 1600
    $captures.Add(
        (Save-TaskbarCapture $preset.Slug 'desktop'))

    $window = New-PresetCaptureWindow
    $window.WindowState = [Windows.WindowState]::Normal
    $window.Left = $workArea.Left +
        [Math]::Max(0, ($workArea.Width - $window.Width) / 2)
    $window.Top = [Math]::Max(
        $workArea.Top,
        $workArea.Bottom - $window.Height - 24)
    $window.Width = 1120
    $window.Height = 620
    $window.Opacity = 1
    Set-CapturePalette `
        @('#491020', '#B34320', '#741B52') `
        'WINDOWED'
    $window.Show()
    $window.Activate() | Out-Null
    $handle =
        [Windows.Interop.WindowInteropHelper]::new($window).Handle
    [AdaptiveAlwaysPresetCaptureNative]::SetForegroundWindow($handle) |
        Out-Null
    [AdaptiveAlwaysPresetCaptureNative]::NotifyWinEvent(
        0x0003, $handle, 0, 0)
    Wait-CaptureUi 2200
    $captures.Add(
        (Save-TaskbarCapture $preset.Slug 'windowed'))

    Set-CapturePalette `
        @('#00A6C8', '#6D28D9', '#DB2777') `
        'MAXIMIZED'
    $window.WindowState = [Windows.WindowState]::Maximized
    $window.Activate() | Out-Null
    [AdaptiveAlwaysPresetCaptureNative]::SetForegroundWindow($handle) |
        Out-Null
    [AdaptiveAlwaysPresetCaptureNative]::NotifyWinEvent(
        0x0003, $handle, 0, 0)
    Wait-CaptureUi 2200
    $captures.Add(
        (Save-TaskbarCapture $preset.Slug 'maximized'))
    $window.Close()
    $script:captureWindow = $null

    $runtimeEvidence[$preset.Slug] = @(
        if (Test-Path -LiteralPath $runtimeLog) {
            Get-Content -LiteralPath $runtimeLog |
                Select-Object -Skip $presetLogStart
        }
    )
    if ($FaultStage -eq 'DuringCapture' -and
        $preset.Slug -eq 'always-capsules') {
        throw 'Injected Always preset fault during capture'
    }
}

if ($FaultStage -eq 'AfterCapture') {
    throw 'Injected Always preset fault after capture'
}

$script:captureShell.UndoMinimizeALL()
[void][Runtime.InteropServices.Marshal]::FinalReleaseComObject(
    $script:captureShell)
$script:captureShell = $null
[Windows.Forms.Cursor]::Position = $script:originalCursorPosition
$script:cursorNeedsRestore = $false
Set-ShowcaseSystemAnimationEnabled `
    -Enabled $script:systemAnimationOriginal
$script:systemAnimationNeedsRestore = $false
Restore-Settings
$script:settingsNeedRestore = $false
Restore-ShowcaseCleanEnvironment -Context $script:cleanContext
$restoreProof = Test-ShowcaseCleanEnvironmentRestored `
    -Context $script:cleanContext
$script:cleanNeedsRestore = $false

foreach ($preset in $captureMatrix) {
    foreach ($scene in $preset.Scenes) {
        $expected = "scene=$($scene.SceneId) mode=$($preset.ModeId)"
        if (-not (
            $runtimeEvidence[$preset.Slug] -match
                [regex]::Escape($expected)
        )) {
            throw (
                "Runtime trace is missing $expected for " +
                $preset.Slug
            )
        }
    }
}

& (Join-Path $PSScriptRoot 'verify-always-preset-captures.ps1') `
    -InputDirectory $stagingRoot

$publishBackup = Join-Path $stagingRoot 'previous'
New-Item -ItemType Directory -Path $publishBackup -Force | Out-Null
$publishItems = [Collections.Generic.List[object]]::new()
foreach ($preset in $captureMatrix) {
    foreach ($scene in $preset.Scenes) {
        $source = Join-Path $stagingRoot `
            "$($preset.Slug)\$($scene.Name).png"
        $destination = $scene.Path
        $backup = Join-Path $publishBackup `
            "$($preset.Slug)-$($scene.Name).png"
        $publishItems.Add([pscustomobject]@{
            Source = $source
            Destination = $destination
            Backup = $backup
            Existed = Test-Path -LiteralPath $destination
        })
    }
}
foreach ($item in $publishItems) {
    if ($item.Existed) {
        Copy-Item -LiteralPath $item.Destination `
            -Destination $item.Backup -Force
    }
}
try {
    foreach ($item in $publishItems) {
        $destinationDirectory =
            Split-Path -Parent $item.Destination
        New-Item -ItemType Directory `
            -Path $destinationDirectory -Force | Out-Null
        Copy-Item -LiteralPath $item.Source `
            -Destination $item.Destination -Force
    }
}
catch {
    $publishFailure = $_
    foreach ($item in $publishItems) {
        if ($item.Existed) {
            Copy-Item -LiteralPath $item.Backup `
                -Destination $item.Destination -Force
        }
        elseif (Test-Path -LiteralPath $item.Destination) {
            Remove-Item -LiteralPath $item.Destination -Force
        }
    }
    throw $publishFailure
}

$captures
"Taskband restored SHA256=$($restoreProof.TaskbandSHA256)"
"Backup retained=$($restoreProof.BackupRoot)"
