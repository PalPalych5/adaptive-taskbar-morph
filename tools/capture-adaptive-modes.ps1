$ErrorActionPreference = 'Stop'
$script:cleanContext = $null
$script:cleanNeedsRestore = $false
$script:settingsNeedRestore = $false
$script:modeShell = $null
trap {
    $failureText = $_ | Out-String
    $cleanupMessages = [Collections.Generic.List[string]]::new()
    if ($script:modeShell) {
        try {
            $script:modeShell.UndoMinimizeALL()
            [void][Runtime.InteropServices.Marshal]::FinalReleaseComObject(
                $script:modeShell)
            $script:modeShell = $null
        }
        catch {
            $cleanupMessages.Add(
                "Desktop restore failed: $($_.Exception.Message)")
        }
    }
    if ($script:settingsNeedRestore -and
        (Get-Command Restore-Settings -ErrorAction SilentlyContinue)) {
        try {
            Restore-Settings
            $script:settingsNeedRestore = $false
            $cleanupMessages.Add('Mode settings restored after failure')
        }
        catch {
            $cleanupMessages.Add(
                "Mode settings restore failed: $($_.Exception.Message)")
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
                "Clean mode environment restored: " + $proof.BackupRoot)
        }
        catch {
            $cleanupMessages.Add(
                "Clean mode restore failed: $($_.Exception.Message)")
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
        '-File', "`"$PSCommandPath`""
    )
    $elevated = Start-Process -FilePath $nativePowerShell -Verb RunAs `
        -WindowStyle Hidden -PassThru -Wait -ArgumentList $arguments
    exit $elevated.ExitCode
}

. (Join-Path $PSScriptRoot 'showcase-capture-support.ps1')
. (Join-Path $PSScriptRoot 'showcase-clean-environment.ps1')

Add-Type -AssemblyName PresentationFramework
Add-Type -AssemblyName System.Drawing
Add-Type -AssemblyName System.Windows.Forms

Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class AdaptiveModeCaptureNative {
    [DllImport("user32.dll")]
    public static extern bool SetProcessDPIAware();

    [DllImport("user32.dll")]
    public static extern bool SetForegroundWindow(IntPtr window);

    [DllImport("user32.dll")]
    public static extern bool SetCursorPos(int x, int y);

    [DllImport("user32.dll")]
    public static extern void mouse_event(
        uint flags,
        uint x,
        uint y,
        uint data,
        UIntPtr extraInfo);
}
'@

[AdaptiveModeCaptureNative]::SetProcessDPIAware() | Out-Null

$workspace = Split-Path -Parent $PSScriptRoot
$outputDirectory = Join-Path $workspace '.local\captures\modes'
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
New-Item -ItemType Directory -Path $outputDirectory -Force | Out-Null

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

function Save-TaskbarCapture([string]$Name) {
    $bounds = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
    $captureHeight = [Math]::Min(160, $bounds.Height)
    $bitmap =
        [System.Drawing.Bitmap]::new($bounds.Width, $captureHeight)
    $graphics = [System.Drawing.Graphics]::FromImage($bitmap)
    try {
        $graphics.CopyFromScreen(
            $bounds.Left,
            $bounds.Bottom - $captureHeight,
            0,
            0,
            $bitmap.Size)
        $path = Join-Path $outputDirectory "$Name.png"
        $bitmap.Save($path, [System.Drawing.Imaging.ImageFormat]::Png)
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

$original = @{}
foreach ($sceneKey in $sceneKeys) {
    $original[$sceneKey] =
        (Get-ItemProperty -LiteralPath $settingsPath).$sceneKey
}
$originalDebug =
    [int](Get-ItemProperty -LiteralPath $settingsPath).
        'advanced.debugLogging'
$logLineCount =
    if (Test-Path -LiteralPath $runtimeLog) {
        @(Get-Content -LiteralPath $runtimeLog).Count
    } else {
        0
    }

$window = [Windows.Window]::new()
$window.Title = 'Adaptive Taskbar Morph mode capture'
$screenBounds = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
$window.WindowStyle = [Windows.WindowStyle]::None
$window.ResizeMode = [Windows.ResizeMode]::NoResize
$window.WindowStartupLocation =
    [Windows.WindowStartupLocation]::Manual
$window.Left = $screenBounds.Left
$window.Top = $screenBounds.Top
$window.Width = $screenBounds.Width
$window.Height = [Math]::Max(1, $screenBounds.Height - 1)
$window.WindowState = [Windows.WindowState]::Normal
$window.Background =
    [Windows.Media.BrushConverter]::new().ConvertFromString('#263248')
$window.ShowInTaskbar = $false

$phase = 0
$failure = $null
$captures = [Collections.Generic.List[string]]::new()
$timer = [Windows.Threading.DispatcherTimer]::new()
$timer.Interval = [TimeSpan]::FromMilliseconds(2200)

function Restore-Settings {
    foreach ($sceneKey in $sceneKeys) {
        Set-RegistryString $sceneKey $original[$sceneKey]
    }
    Set-RegistryDword 'advanced.debugLogging' $originalDebug
    Notify-SettingsChanged
}

$script:cleanContext =
    New-ShowcaseCleanEnvironmentContext -Workspace $workspace
$script:cleanNeedsRestore = $true
Enter-ShowcaseCleanEnvironment -Context $script:cleanContext
$script:settingsNeedRestore = $true

$timer.Add_Tick({
    try {
        $script:phase++
        switch ($script:phase) {
            1 {
                $script:captures.Add(
                    (Save-TaskbarCapture 'capsules'))
                Set-AllScenes 'adaptiveColorOnly'
            }
            2 {
                $script:captures.Add(
                    (Save-TaskbarCapture 'adaptive-color-only'))
                Set-AllScenes 'fullBar'
            }
            3 {
                $script:captures.Add(
                    (Save-TaskbarCapture 'full-bar'))
                Set-AllScenes 'windowsDefault'
            }
            4 {
                $script:captures.Add(
                    (Save-TaskbarCapture 'windows-default'))
                Set-AllScenes 'transparent'
            }
            5 {
                $script:captures.Add(
                    (Save-TaskbarCapture 'transparent'))
                $script:window.Close()
                $script:timer.Stop()
                [Windows.Threading.Dispatcher]::CurrentDispatcher.
                    BeginInvokeShutdown(
                        [Windows.Threading.DispatcherPriority]::Background)
            }
        }
    }
    catch {
        $script:failure = $_
        $script:timer.Stop()
        if ($script:window.IsVisible) {
            $script:window.Close()
        }
        [Windows.Threading.Dispatcher]::CurrentDispatcher.
            BeginInvokeShutdown(
                [Windows.Threading.DispatcherPriority]::Background)
    }
})

Set-RegistryDword 'advanced.debugLogging' 1
Set-AllScenes 'capsules'
$script:modeShell = New-Object -ComObject Shell.Application
$script:modeShell.MinimizeAll()
Start-Sleep -Milliseconds 1000
[AdaptiveModeCaptureNative]::SetCursorPos(
    $screenBounds.Left + 10,
    $screenBounds.Top + 10) | Out-Null
[AdaptiveModeCaptureNative]::mouse_event(
    0x0002, 0, 0, 0, [UIntPtr]::Zero)
[AdaptiveModeCaptureNative]::mouse_event(
    0x0004, 0, 0, 0, [UIntPtr]::Zero)
[AdaptiveModeCaptureNative]::SetCursorPos(
    $screenBounds.Right - 10,
    $screenBounds.Top + 10) | Out-Null
Start-Sleep -Milliseconds 500
$timer.Start()
[Windows.Threading.Dispatcher]::Run()

if ($failure) {
    throw $failure
}

$script:modeShell.UndoMinimizeALL()
[void][Runtime.InteropServices.Marshal]::FinalReleaseComObject(
    $script:modeShell)
$script:modeShell = $null
Restore-Settings
$script:settingsNeedRestore = $false
Restore-ShowcaseCleanEnvironment -Context $script:cleanContext
$restoreProof = Test-ShowcaseCleanEnvironmentRestored `
    -Context $script:cleanContext
$script:cleanNeedsRestore = $false

foreach ($capture in $captures) {
    if (-not (Test-Path -LiteralPath $capture -PathType Leaf)) {
        throw "Capture is missing: $capture"
    }
}

$newLogLines =
    if (Test-Path -LiteralPath $runtimeLog) {
        @(Get-Content -LiteralPath $runtimeLog |
            Select-Object -Skip $logLineCount)
    } else {
        @()
    }
foreach ($expectedMode in 0..4) {
    $expected = "mode=$expectedMode"
    if (-not ($newLogLines -match [regex]::Escape($expected))) {
        throw "Runtime trace is missing expected visual mode: $expected"
    }
}

$captures
"Taskband restored SHA256=$($restoreProof.TaskbandSHA256)"
"Backup retained=$($restoreProof.BackupRoot)"
