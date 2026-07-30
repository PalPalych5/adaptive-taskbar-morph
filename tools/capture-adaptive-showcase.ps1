param(
    [string]$OutputPath,

    [ValidateSet(
        'None',
        'AfterBackup',
        'AfterPins',
        'AfterDesktop',
        'AfterNeutralApps',
        'DuringCapture'
    )]
    [string]$FaultStage = 'None'
)

$ErrorActionPreference = 'Stop'
if (-not $OutputPath) {
    $OutputPath = Join-Path (Split-Path -Parent $PSScriptRoot) `
        '.local\showcase-capture-result.txt'
}
$OutputPath = [IO.Path]::GetFullPath($OutputPath)
$outputDirectory = Split-Path -Parent $OutputPath
New-Item -ItemType Directory -Path $outputDirectory -Force | Out-Null
$script:cleanContext = $null
$script:cleanNeedsRestore = $false
$script:settingsNeedRestore = $false
$script:systemAnimationOriginal = $null
$script:systemAnimationNeedsRestore = $false
$script:captureWorker = $null
$script:morphOverlayWindow = $null
$script:originalCursorPosition = $null
$script:cursorNeedsRestore = $false
trap {
    $failureText = $_ | Out-String
    $cleanupMessages = [Collections.Generic.List[string]]::new()
    if ($script:captureWorker -and
        -not $script:captureWorker.HasExited) {
        try {
            Stop-Process -Id $script:captureWorker.Id -Force
            $cleanupMessages.Add('Capture worker stopped after failure')
        }
        catch {
            $cleanupMessages.Add(
                "Capture worker stop failed: $($_.Exception.Message)")
        }
    }
    if ($script:morphOverlayWindow) {
        try {
            $script:morphOverlayWindow.Close()
            $cleanupMessages.Add('Morph overlay closed after failure')
        }
        catch {
            $cleanupMessages.Add(
                "Morph overlay close failed: $($_.Exception.Message)")
        }
    }
    if ($script:cursorNeedsRestore -and $script:originalCursorPosition) {
        try {
            [System.Windows.Forms.Cursor]::Position =
                $script:originalCursorPosition
            $script:cursorNeedsRestore = $false
            $cleanupMessages.Add('Mouse cursor position restored after failure')
        }
        catch {
            $cleanupMessages.Add(
                "Mouse cursor restore failed: $($_.Exception.Message)")
        }
    }
    if ($script:systemAnimationNeedsRestore -and
        (Get-Command Restore-ShowcaseSystemAnimation `
            -ErrorAction SilentlyContinue)) {
        try {
            Restore-ShowcaseSystemAnimation
            $cleanupMessages.Add(
                'Windows system animation restored after failure')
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
            $cleanupMessages.Add('Adaptive settings restored after failure')
        }
        catch {
            $cleanupMessages.Add(
                "Adaptive settings restore failed: $($_.Exception.Message)")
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
                "Clean environment restored after failure: " +
                $proof.BackupRoot)
        }
        catch {
            $cleanupMessages.Add(
                "Clean environment restore failed: $($_.Exception.Message)")
        }
    }
    @($failureText.TrimEnd()) + $cleanupMessages |
        Set-Content -LiteralPath $OutputPath -Encoding UTF8
    [Environment]::Exit(1)
}

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole(
        [Security.Principal.WindowsBuiltInRole]::Administrator)) {
    if (Test-Path -LiteralPath $OutputPath) {
        Remove-Item -LiteralPath $OutputPath -Force
    }
    $nativePowerShell =
        "$env:windir\System32\WindowsPowerShell\v1.0\powershell.exe"
    $arguments = @(
        '-NoProfile',
        '-ExecutionPolicy', 'Bypass',
        '-File', "`"$PSCommandPath`"",
        '-OutputPath', "`"$OutputPath`"",
        '-FaultStage', $FaultStage
    )
    $elevated = Start-Process -FilePath $nativePowerShell -Verb RunAs `
        -WindowStyle Hidden -PassThru -Wait -ArgumentList $arguments
    if (Test-Path -LiteralPath $OutputPath) {
        Get-Content -LiteralPath $OutputPath
    }
    exit $elevated.ExitCode
}

. (Join-Path $PSScriptRoot 'showcase-capture-support.ps1')
. (Join-Path $PSScriptRoot 'showcase-clean-environment.ps1')

function Restore-ShowcaseSystemAnimation {
    if (-not $script:systemAnimationNeedsRestore) {
        return
    }

    Set-ShowcaseSystemAnimationEnabled `
        -Enabled ([bool]$script:systemAnimationOriginal)
    $script:systemAnimationNeedsRestore = $false
}

Add-Type -AssemblyName PresentationFramework
Add-Type -AssemblyName System.Drawing
Add-Type -AssemblyName System.Windows.Forms

Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class AdaptiveShowcaseCaptureNative {
    [StructLayout(LayoutKind.Sequential)]
    public struct RECT {
        public int Left;
        public int Top;
        public int Right;
        public int Bottom;
    }

    [DllImport("user32.dll")]
    public static extern bool SetProcessDPIAware();

    [DllImport("user32.dll")]
    public static extern IntPtr GetForegroundWindow();

    [DllImport("user32.dll")]
    public static extern bool SetForegroundWindow(IntPtr window);

    [DllImport("user32.dll")]
    public static extern void NotifyWinEvent(
        uint eventId,
        IntPtr window,
        int objectId,
        int childId);

    [DllImport("user32.dll", SetLastError = true)]
    private static extern bool GetWindowRect(
        IntPtr window,
        out RECT rectangle);

    [DllImport("user32.dll", SetLastError = true)]
    private static extern bool SetWindowPos(
        IntPtr window,
        IntPtr insertAfter,
        int x,
        int y,
        int width,
        int height,
        uint flags);

    [DllImport("user32.dll", CharSet = CharSet.Unicode)]
    private static extern IntPtr FindWindow(
        string className,
        string windowName);

    public static int[] GetWindowBounds(IntPtr window) {
        RECT rectangle;
        if (!GetWindowRect(window, out rectangle)) {
            throw new System.ComponentModel.Win32Exception(
                Marshal.GetLastWin32Error());
        }
        return new int[] {
            rectangle.Left,
            rectangle.Top,
            rectangle.Right - rectangle.Left,
            rectangle.Bottom - rectangle.Top
        };
    }

    public static void SetWindowBounds(
            IntPtr window,
            int x,
            int y,
            int width,
            int height) {
        const uint SWP_NOZORDER = 0x0004;
        const uint SWP_NOACTIVATE = 0x0010;
        const uint SWP_NOOWNERZORDER = 0x0200;
        if (!SetWindowPos(
                window,
                IntPtr.Zero,
                x,
                y,
                width,
                height,
                SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER)) {
            throw new System.ComponentModel.Win32Exception(
                Marshal.GetLastWin32Error());
        }
    }

    [DllImport("user32.dll", EntryPoint = "GetWindowLongPtrW")]
    private static extern IntPtr GetWindowLongPtr(
        IntPtr window,
        int index);

    [DllImport("user32.dll", EntryPoint = "SetWindowLongPtrW")]
    private static extern IntPtr SetWindowLongPtr(
        IntPtr window,
        int index,
        IntPtr value);

    public static void MakeWindowNoActivate(IntPtr window) {
        const int GWL_EXSTYLE = -20;
        const long WS_EX_TOOLWINDOW = 0x00000080L;
        const long WS_EX_NOACTIVATE = 0x08000000L;
        long extendedStyle =
            GetWindowLongPtr(window, GWL_EXSTYLE).ToInt64();
        SetWindowLongPtr(
            window,
            GWL_EXSTYLE,
            new IntPtr(
                extendedStyle | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE));
    }

    public static void PlaceWindowBehindTaskbar(IntPtr window) {
        const uint SWP_NOSIZE = 0x0001;
        const uint SWP_NOMOVE = 0x0002;
        const uint SWP_NOACTIVATE = 0x0010;
        IntPtr taskbar = FindWindow("Shell_TrayWnd", null);
        if (taskbar == IntPtr.Zero) {
            throw new InvalidOperationException(
                "Primary taskbar window was not found");
        }
        if (!SetWindowPos(
                window,
                taskbar,
                0,
                0,
                0,
                0,
                SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE)) {
            throw new System.ComponentModel.Win32Exception(
                Marshal.GetLastWin32Error());
        }
    }
}
'@

[AdaptiveShowcaseCaptureNative]::SetProcessDPIAware() | Out-Null

$workspace = Split-Path -Parent $PSScriptRoot
$captureRoot = Join-Path $workspace '.local\captures'
$frameDirectory = Join-Path $captureRoot 'showcase-transition'
$adaptiveDirectory = Join-Path $captureRoot 'adaptive'
$runtimeLog = 'C:\tmp\adaptive-taskbar-morph-runtime.log'
$registryPath =
    'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine\Mods' +
    '\local@adaptive-taskbar-morph'
$settingsPath = "$registryPath\Settings"

New-Item -ItemType Directory -Path $frameDirectory -Force | Out-Null
New-Item -ItemType Directory -Path $adaptiveDirectory -Force | Out-Null
Get-ChildItem -LiteralPath $frameDirectory -File |
    Remove-Item -Force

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

function Get-LogLineCount {
    if (Test-Path -LiteralPath $runtimeLog) {
        return @(Get-Content -LiteralPath $runtimeLog).Count
    }
    return 0
}

function Get-LatestAdaptiveLine([int]$StartLine) {
    if (-not (Test-Path -LiteralPath $runtimeLog)) {
        return $null
    }
    $match = Get-Content -LiteralPath $runtimeLog |
        Select-Object -Skip $StartLine |
        Select-String -Pattern 'Adaptive apply' |
        Select-Object -Last 1
    return $match.Line
}

function Get-RuntimeLogOffset {
    if (-not (Test-Path -LiteralPath $runtimeLog -PathType Leaf)) {
        return [int64]0
    }
    return [int64](Get-Item -LiteralPath $runtimeLog).Length
}

function Get-RuntimeLogLinesBetweenOffsets(
    [int64]$StartOffset,
    [int64]$EndOffset
) {
    if ($EndOffset -le $StartOffset) {
        return @()
    }

    $stream = [IO.FileStream]::new(
        $runtimeLog,
        [IO.FileMode]::Open,
        [IO.FileAccess]::Read,
        [IO.FileShare]::ReadWrite)
    try {
        [void]$stream.Seek($StartOffset, [IO.SeekOrigin]::Begin)
        $remaining = $EndOffset - $StartOffset
        $buffer = [byte[]]::new([int]$remaining)
        $read = 0
        while ($read -lt $buffer.Length) {
            $count = $stream.Read(
                $buffer,
                $read,
                $buffer.Length - $read)
            if ($count -eq 0) {
                break
            }
            $read += $count
        }
        $text = [Text.Encoding]::UTF8.GetString($buffer, 0, $read)
        return @($text -split '\r?\n')
    }
    finally {
        $stream.Dispose()
    }
}

function Save-TaskbarFrame([int]$Index) {
    $bounds = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
    $captureHeight = [Math]::Min(240, $bounds.Height)
    $bitmap = [System.Drawing.Bitmap]::new(
        $bounds.Width,
        $captureHeight,
        [System.Drawing.Imaging.PixelFormat]::Format24bppRgb)
    $graphics = [System.Drawing.Graphics]::FromImage($bitmap)
    try {
        try {
            $graphics.CopyFromScreen(
                $bounds.Left,
                $bounds.Bottom - $captureHeight,
                0,
                0,
                $bitmap.Size)
        }
        finally {
            $graphics.Dispose()
        }
        $rectangle =
            [System.Drawing.Rectangle]::new(
                0, 0, $bitmap.Width, $bitmap.Height)
        $bitmapData = $bitmap.LockBits(
            $rectangle,
            [System.Drawing.Imaging.ImageLockMode]::ReadOnly,
            [System.Drawing.Imaging.PixelFormat]::Format24bppRgb)
        try {
            $pixelBytes = [byte[]]::new(
                [Math]::Abs($bitmapData.Stride) * $bitmap.Height)
            [Runtime.InteropServices.Marshal]::Copy(
                $bitmapData.Scan0,
                $pixelBytes,
                0,
                $pixelBytes.Length)
        }
        finally {
            $bitmap.UnlockBits($bitmapData)
        }
        $path =
            Join-Path $frameDirectory ('frame-{0:D3}.bmp' -f $Index)
        $script:frameWriter.Enqueue(
            $pixelBytes,
            $bitmap.Width,
            $bitmap.Height,
            $path)
        return $path
    }
    finally {
        $bitmap.Dispose()
    }
}

function Save-ShowcasePngCopy(
    [string]$Source,
    [string]$Destination
) {
    $bitmap = [System.Drawing.Bitmap]::FromFile($Source)
    try {
        $bitmap.Save(
            $Destination,
            [System.Drawing.Imaging.ImageFormat]::Png)
    }
    finally {
        $bitmap.Dispose()
    }
}

function Get-ShowcasePngDestinations([int]$Index) {
    switch ($Index) {
        24 {
            return (Join-Path $captureRoot 'desktop.png')
        }
        66 {
            return (Join-Path $captureRoot 'windowed.png')
        }
        120 {
            Join-Path $adaptiveDirectory 'cool.png'
            Join-Path $captureRoot 'maximized.png'
            return
        }
        174 {
            return (Join-Path $adaptiveDirectory 'warm.png')
        }
        270 {
            return (Join-Path $adaptiveDirectory 'mixed.png')
        }
        default {
            return
        }
    }
}

function New-ShowcaseBrush([string[]]$Colors) {
    $brush = [Windows.Media.LinearGradientBrush]::new()
    $brush.StartPoint = [Windows.Point]::new(0, 0.5)
    $brush.EndPoint = [Windows.Point]::new(1, 0.5)
    for ($index = 0; $index -lt $Colors.Count; $index++) {
        $offset = $index / [Math]::Max(1, $Colors.Count - 1)
        $color =
            [Windows.Media.ColorConverter]::ConvertFromString($Colors[$index])
        $brush.GradientStops.Add(
            [Windows.Media.GradientStop]::new($color, $offset))
    }
    return $brush
}

function Convert-ShowcaseColor([string]$Color) {
    return [Windows.Media.ColorConverter]::ConvertFromString($Color)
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
    Set-RegistryString 'scenes.desktop' $original['scenes.desktop']
    Set-RegistryString 'scenes.windowed' $original['scenes.windowed']
    Set-RegistryString 'scenes.maximized' $original['scenes.maximized']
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
$environmentFaultStage = if ($FaultStage -eq 'DuringCapture') {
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
Set-RegistryString 'preset' 'adaptiveMorph'
Set-RegistryString 'scenes.desktop' 'usePreset'
Set-RegistryString 'scenes.windowed' 'usePreset'
Set-RegistryString 'scenes.maximized' 'usePreset'
Set-RegistryString 'fullBarAppearance.colorMode' 'adaptive'
Set-RegistryDword 'fullBarAppearance.adaptiveStrength' 65
Set-RegistryDword 'advanced.debugLogging' 1
$readyLogStart = Get-LogLineCount
Notify-SettingsChanged

$uiReady = $false
for ($attempt = 0; $attempt -lt 80; $attempt++) {
    if (Test-Path -LiteralPath $runtimeLog) {
        $uiReady = [bool](
            Get-Content -LiteralPath $runtimeLog |
                Select-Object -Skip $readyLogStart |
                Select-String -SimpleMatch `
                    'Full bar XAML brush adaptive=1 controller=1' |
                Select-Object -First 1)
    }
    if ($uiReady) {
        break
    }
    Start-Sleep -Milliseconds 250
}
if (-not $uiReady) {
    throw 'Adaptive full-bar UI was not ready within 20 seconds'
}
Start-Sleep -Milliseconds 500

$window = [Windows.Window]::new()
$window.Title = 'Adaptive Taskbar Morph showcase'
$window.Width = 1120
$window.Height = 620
$window.WindowStartupLocation =
    [Windows.WindowStartupLocation]::Manual
$window.Left = [Math]::Max(
    0,
    ([Windows.SystemParameters]::PrimaryScreenWidth - $window.Width) / 2)
$window.Top = [Windows.SystemParameters]::PrimaryScreenHeight - 1
$window.ShowInTaskbar = $false
$window.Opacity = 0

$grid = [Windows.Controls.Grid]::new()
$label = [Windows.Controls.TextBlock]::new()
$label.Text = 'WINDOWED'
$label.Foreground =
    [Windows.Media.BrushConverter]::new().ConvertFromString('#EAF2FF')
$label.FontFamily = [Windows.Media.FontFamily]::new('Segoe UI Semibold')
$label.FontSize = 34
$label.HorizontalAlignment = [Windows.HorizontalAlignment]::Center
$label.VerticalAlignment = [Windows.VerticalAlignment]::Bottom
$label.Margin = [Windows.Thickness]::new(0, 0, 0, 92)
$label.Opacity = 0.9
$grid.Children.Add($label) | Out-Null
$window.Content = $grid

function Set-ShowcaseForeground {
    $handle =
        [Windows.Interop.WindowInteropHelper]::new($window).Handle
    if ($handle -eq [IntPtr]::Zero) {
        throw 'Showcase window does not have a native handle'
    }
    if ([AdaptiveShowcaseCaptureNative]::GetForegroundWindow() -eq
        $handle) {
        return
    }

    [System.Windows.Forms.SendKeys]::SendWait('%')
    $window.Activate() | Out-Null
    [AdaptiveShowcaseCaptureNative]::SetForegroundWindow($handle) |
        Out-Null

    for ($attempt = 0; $attempt -lt 20; $attempt++) {
        if ([AdaptiveShowcaseCaptureNative]::GetForegroundWindow() -eq
            $handle) {
            return
        }
        Start-Sleep -Milliseconds 50
        $window.Activate() | Out-Null
        [AdaptiveShowcaseCaptureNative]::SetForegroundWindow($handle) |
            Out-Null
    }
    throw 'Showcase window could not become the foreground window'
}

function Notify-ShowcaseContentChanged {
    $handle =
        [Windows.Interop.WindowInteropHelper]::new($window).Handle
    if ($handle -eq [IntPtr]::Zero) {
        throw 'Showcase window does not have a native handle'
    }
    [AdaptiveShowcaseCaptureNative]::NotifyWinEvent(
        0x0003,
        $handle,
        0,
        0)
}

function New-ShowcaseEase {
    $easing = [Windows.Media.Animation.CubicEase]::new()
    $easing.EasingMode =
        [Windows.Media.Animation.EasingMode]::EaseInOut
    return $easing
}

function Start-ShowcaseWindowEntrance {
    $targetTop = [Math]::Max(
        0,
        ([Windows.SystemParameters]::PrimaryScreenHeight -
            $window.ActualHeight) / 2)
    $animation = [Windows.Media.Animation.DoubleAnimation]::new()
    $animation.From = $window.Top
    $animation.To = $targetTop
    $animation.Duration =
        [Windows.Duration]::new([TimeSpan]::FromMilliseconds(500))
    $animation.EasingFunction = New-ShowcaseEase
    $animation.FillBehavior =
        [Windows.Media.Animation.FillBehavior]::HoldEnd
    $window.BeginAnimation(
        [Windows.Window]::TopProperty,
        $animation,
        [Windows.Media.Animation.HandoffBehavior]::SnapshotAndReplace)
}

function Start-ShowcaseWindowExpansion {
    $script:morphStartBounds = @(
        [double]$window.Left,
        [double]$window.Top,
        [double]$window.ActualWidth,
        [double]$window.ActualHeight
    )
    Set-ShowcaseWindowExpansionFrame `
        -Frame $script:timeline.MorphStartFrame
    if (-not $script:morphOverlayWindow.IsVisible) {
        $script:morphOverlayWindow.Show()
    }
    $handle = [Windows.Interop.WindowInteropHelper]::new(
        $script:morphOverlayWindow).Handle
    [AdaptiveShowcaseCaptureNative]::MakeWindowNoActivate($handle)
    [AdaptiveShowcaseCaptureNative]::PlaceWindowBehindTaskbar($handle)
}

function Set-ShowcaseWindowExpansionFrame([int]$Frame) {
    if (-not $script:morphStartBounds) {
        throw 'Showcase morph overlay was not initialized'
    }

    $firstFrame = $script:timeline.MorphStartFrame
    $lastFrame = $script:timeline.MaximizeFrame
    $linear = [Math]::Max(
        0,
        [Math]::Min(
            1,
            ($Frame - $firstFrame) / ($lastFrame - $firstFrame)))
    $eased = $linear * $linear * (3 - 2 * $linear)
    $start = $script:morphStartBounds
    $workArea = [Windows.SystemParameters]::WorkArea
    $x = [int][Math]::Round(
        $start[0] + ($workArea.Left - $start[0]) * $eased)
    $y = [int][Math]::Round(
        $start[1] + ($workArea.Top - $start[1]) * $eased)
    $width = [int][Math]::Round(
        $start[2] +
        ($workArea.Width - $start[2]) *
        $eased)
    $height = [int][Math]::Round(
        $start[3] +
        ($workArea.Height - $start[3]) *
        $eased)
    [Windows.Controls.Canvas]::SetLeft($script:morphOverlayBorder, $x)
    [Windows.Controls.Canvas]::SetTop($script:morphOverlayBorder, $y)
    $script:morphOverlayBorder.Width = $width
    $script:morphOverlayBorder.Height = $height
}

function Animate-ShowcasePalette(
    [string]$Name,
    [string[]]$Colors,
    [int]$DurationMilliseconds = 700
) {
    if ($Colors.Count -ne $showcaseBrush.GradientStops.Count) {
        throw 'Showcase palette does not match the gradient stop count'
    }

    $duration =
        [Windows.Duration]::new(
            [TimeSpan]::FromMilliseconds($DurationMilliseconds))
    for ($index = 0; $index -lt $Colors.Count; $index++) {
        $stop = $showcaseBrush.GradientStops[$index]
        $animation = [Windows.Media.Animation.ColorAnimation]::new()
        $animation.From = $stop.Color
        $animation.To = Convert-ShowcaseColor $Colors[$index]
        $animation.Duration = $duration
        $animation.FillBehavior =
            [Windows.Media.Animation.FillBehavior]::HoldEnd
        $animation.EasingFunction = New-ShowcaseEase
        $stop.BeginAnimation(
            [Windows.Media.GradientStop]::ColorProperty,
            $animation,
            [Windows.Media.Animation.HandoffBehavior]::SnapshotAndReplace)
    }

    $label.Text = $Name
    $label.BeginAnimation(
        [Windows.UIElement]::OpacityProperty,
        $null)
    $label.Opacity = 0
    $labelAnimation = [Windows.Media.Animation.DoubleAnimation]::new()
    $labelAnimation.From = 0
    $labelAnimation.To = 0.9
    $labelAnimation.BeginTime = [TimeSpan]::FromMilliseconds(160)
    $labelAnimation.Duration =
        [Windows.Duration]::new([TimeSpan]::FromMilliseconds(420))
    $labelAnimation.EasingFunction =
        [Windows.Media.Animation.CubicEase]::new()
    $label.BeginAnimation(
        [Windows.UIElement]::OpacityProperty,
        $labelAnimation,
        [Windows.Media.Animation.HandoffBehavior]::SnapshotAndReplace)
    $script:showcasePaletteTargetColors = @($Colors)
}

function Complete-ShowcasePalette {
    if (-not $script:showcasePaletteTargetColors -or
        $script:showcasePaletteTargetColors.Count -ne
            $showcaseBrush.GradientStops.Count) {
        throw 'Showcase palette target was not initialized'
    }
    for ($index = 0;
        $index -lt $showcaseBrush.GradientStops.Count;
        $index++) {
        $stop = $showcaseBrush.GradientStops[$index]
        $stop.BeginAnimation(
            [Windows.Media.GradientStop]::ColorProperty,
            $null)
        $stop.Color =
            Convert-ShowcaseColor $script:showcasePaletteTargetColors[$index]
    }
}

$showcaseBrush =
    New-ShowcaseBrush @('#071B3C', '#08737C', '#144A7A')
$grid.Background = $showcaseBrush

$morphOverlayWindow = [Windows.Window]::new()
$morphOverlayWindow.WindowStyle = [Windows.WindowStyle]::None
$morphOverlayWindow.ResizeMode = [Windows.ResizeMode]::NoResize
$morphOverlayWindow.AllowsTransparency = $true
$morphOverlayWindow.Background = [Windows.Media.Brushes]::Transparent
$morphOverlayWindow.ShowInTaskbar = $false
$morphOverlayWindow.ShowActivated = $false
$morphOverlayWindow.Left = 0
$morphOverlayWindow.Top = 0
$morphOverlayWindow.Width =
    [Windows.SystemParameters]::PrimaryScreenWidth
$morphOverlayWindow.Height =
    [Windows.SystemParameters]::PrimaryScreenHeight
$morphOverlayCanvas = [Windows.Controls.Canvas]::new()
$morphOverlayCanvas.Background =
    [Windows.Media.Brushes]::Transparent
$morphOverlayBorder = [Windows.Controls.Border]::new()
$morphOverlayBorder.Background = $showcaseBrush
$morphOverlayBorder.CornerRadius = [Windows.CornerRadius]::new(12)
$morphOverlayLabel = [Windows.Controls.TextBlock]::new()
$morphOverlayLabel.Text = 'WINDOWED'
$morphOverlayLabel.Foreground = $label.Foreground
$morphOverlayLabel.FontFamily = $label.FontFamily
$morphOverlayLabel.FontSize = $label.FontSize
$morphOverlayLabel.HorizontalAlignment =
    [Windows.HorizontalAlignment]::Center
$morphOverlayLabel.VerticalAlignment =
    [Windows.VerticalAlignment]::Bottom
$morphOverlayLabel.Margin = [Windows.Thickness]::new(0, 0, 0, 92)
$morphOverlayLabel.Opacity = 0.9
$morphOverlayBorder.Child = $morphOverlayLabel
$morphOverlayCanvas.Children.Add($morphOverlayBorder) | Out-Null
$morphOverlayWindow.Content = $morphOverlayCanvas
$script:morphOverlayWindow = $morphOverlayWindow
$script:morphOverlayBorder = $morphOverlayBorder
$script:morphOverlayLabel = $morphOverlayLabel

$shell = New-Object -ComObject Shell.Application
$frame = 0
$failure = $null
$traceEvidence = [Collections.Generic.List[string]]::new()
$timeline = Get-ShowcaseTimeline
$paletteLogOffsets = @{}
$captureBounds = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
$captureHeight = [Math]::Min(240, $captureBounds.Height)
$script:originalCursorPosition =
    [System.Windows.Forms.Cursor]::Position
$script:cursorNeedsRestore = $true
[System.Windows.Forms.Cursor]::Position = [Drawing.Point]::new(
    $captureBounds.Right - 16,
    $captureBounds.Top + 16)
$workerRoot = Join-Path $captureRoot 'showcase-worker'
New-Item -ItemType Directory -Path $workerRoot -Force | Out-Null
$workerReady = Join-Path $workerRoot 'ready'
$workerGo = Join-Path $workerRoot 'go'
$workerResult = Join-Path $workerRoot 'result.json'
@($workerReady, $workerGo, $workerResult) |
    Where-Object { Test-Path -LiteralPath $_ } |
    Remove-Item -Force
$workerPowerShell =
    "$env:windir\System32\WindowsPowerShell\v1.0\powershell.exe"
$workerArguments = @(
    '-NoProfile',
    '-ExecutionPolicy', 'Bypass',
    '-File', "`"$(Join-Path $PSScriptRoot 'showcase-frame-worker.ps1')`"",
    '-FrameDirectory', "`"$frameDirectory`"",
    '-ReadyPath', "`"$workerReady`"",
    '-GoPath', "`"$workerGo`"",
    '-ResultPath', "`"$workerResult`"",
    '-Left', $captureBounds.Left,
    '-Top', ($captureBounds.Bottom - $captureHeight),
    '-Width', $captureBounds.Width,
    '-Height', $captureHeight,
    '-FrameCount', $timeline.FrameCount,
    '-FramesPerSecond', $timeline.FramesPerSecond
)
$script:captureWorker = Start-Process `
    -FilePath $workerPowerShell `
    -ArgumentList $workerArguments `
    -WindowStyle Hidden `
    -PassThru
for ($attempt = 0; $attempt -lt 600; $attempt++) {
    if (Test-Path -LiteralPath $workerReady -PathType Leaf) {
        break
    }
    if ($script:captureWorker.HasExited) {
        throw 'Capture worker exited before becoming ready'
    }
    Start-Sleep -Milliseconds 100
}
if (-not (Test-Path -LiteralPath $workerReady -PathType Leaf)) {
    throw 'Capture worker was not ready within 60 seconds'
}
$script:systemAnimationOriginal =
    Get-ShowcaseSystemAnimationEnabled
$script:systemAnimationNeedsRestore = $true
Set-ShowcaseSystemAnimationEnabled -Enabled $false
$captureStopwatch = [Diagnostics.Stopwatch]::new()
$timer = [Windows.Threading.DispatcherTimer]::new()
$timer.Interval = [TimeSpan]::FromMilliseconds(10)
$timer.Add_Tick({
    try {
        if ($script:captureWorker.HasExited -and
            $script:captureWorker.ExitCode -ne 0) {
            throw 'Capture worker failed during recording'
        }
        $targetFrame = [Math]::Min(
            $script:timeline.FrameCount,
            [Math]::Floor(
                $script:captureStopwatch.Elapsed.TotalMilliseconds /
                (1000 / $script:timeline.FramesPerSecond)
            ) + 1)
        while ($script:frame -lt $targetFrame) {
            $script:frame++
            switch ($script:frame) {
            25 {
                $script:window.WindowState = [Windows.WindowState]::Normal
                $script:window.Opacity = 1
                $script:window.Show()
                Set-ShowcaseForeground
                Start-ShowcaseWindowEntrance
            }
            67 {
                Start-ShowcaseWindowExpansion
            }
            85 {
                $script:paletteLogOffsets.Cool = Get-RuntimeLogOffset
                Set-ShowcaseWindowExpansionFrame `
                    -Frame $script:timeline.MaximizeFrame
                $script:window.WindowState = [Windows.WindowState]::Maximized
                $script:label.Text = 'COOL'
                $script:morphOverlayLabel.Text = 'COOL'
            }
            88 {
                Notify-ShowcaseContentChanged
            }
            121 {
                $script:paletteLogOffsets.Warm = Get-RuntimeLogOffset
                Animate-ShowcasePalette 'WARM' `
                    @('#491020', '#B34320', '#741B52') `
                    -DurationMilliseconds 120
            }
            93 {
                $script:morphOverlayWindow.Hide()
            }
            125 {
                Complete-ShowcasePalette
                Notify-ShowcaseContentChanged
            }
            150 {
                if ($FaultStage -eq 'DuringCapture') {
                    throw 'Injected showcase fault during capture'
                }
            }
            175 {
                $script:paletteLogOffsets.Mixed = Get-RuntimeLogOffset
                Animate-ShowcasePalette 'MIXED' `
                    @('#00A6C8', '#6D28D9', '#DB2777') `
                    -DurationMilliseconds 120
            }
            179 {
                Complete-ShowcasePalette
                Notify-ShowcaseContentChanged
            }
            }
            if ($script:frame -ge $script:timeline.MorphStartFrame -and
                $script:frame -lt $script:timeline.MaximizeFrame) {
                Set-ShowcaseWindowExpansionFrame -Frame $script:frame
            }
        }
        if ($script:frame -ge $script:timeline.FrameCount -and
            $script:captureWorker.HasExited) {
                if ($script:morphOverlayWindow.IsVisible) {
                    $script:morphOverlayWindow.Hide()
                }
                $script:window.Close()
                $script:shell.UndoMinimizeALL()
                $script:timer.Stop()
                [Windows.Threading.Dispatcher]::CurrentDispatcher.
                    BeginInvokeShutdown(
                        [Windows.Threading.DispatcherPriority]::Background)
        }
    }
    catch {
        $script:failure = $_
        $script:timer.Stop()
        if ($script:window.IsVisible) {
            $script:window.Close()
        }
        if ($script:morphOverlayWindow.IsVisible) {
            $script:morphOverlayWindow.Hide()
        }
        $script:shell.UndoMinimizeALL()
        [Windows.Threading.Dispatcher]::CurrentDispatcher.
            BeginInvokeShutdown(
                [Windows.Threading.DispatcherPriority]::Background)
    }
})

$shell.MinimizeAll()
Start-Sleep -Milliseconds 500
[System.Windows.Forms.SendKeys]::SendWait('{ESC}')
Start-Sleep -Milliseconds 700
$captureStopwatch.Start()
Set-Content -LiteralPath $workerGo -Value 'go' -Encoding ASCII
$timer.Start()
[Windows.Threading.Dispatcher]::Run()
$captureStopwatch.Stop()
$script:captureWorker.WaitForExit()
if (-not (Test-Path -LiteralPath $workerResult -PathType Leaf)) {
    throw 'Capture worker did not write a result'
}
$workerOutcome =
    Get-Content -LiteralPath $workerResult -Raw |
    ConvertFrom-Json
if (-not $workerOutcome.Success) {
    throw "Capture worker failed: $($workerOutcome.Error)"
}
[double[]]$captureTimestamps = @($workerOutcome.Timestamps)
[void][Runtime.InteropServices.Marshal]::FinalReleaseComObject($shell)
[System.Windows.Forms.Cursor]::Position =
    $script:originalCursorPosition
$script:cursorNeedsRestore = $false

if ($failure) {
    throw $failure
}

$logEndOffset = Get-RuntimeLogOffset
$traceRanges = @(
    @('Cool', $paletteLogOffsets.Cool, $paletteLogOffsets.Warm),
    @('Warm', $paletteLogOffsets.Warm, $paletteLogOffsets.Mixed),
    @('Mixed', $paletteLogOffsets.Mixed, $logEndOffset)
)
foreach ($range in $traceRanges) {
    $line = Get-RuntimeLogLinesBetweenOffsets `
        -StartOffset ([int64]$range[1]) `
        -EndOffset ([int64]$range[2]) |
        Select-String -Pattern 'Adaptive apply' |
        Select-Object -Last 1
    if ($line) {
        $traceEvidence.Add("$($range[0])|$($line.Line)")
    }
}

foreach ($snapshotFrame in @(24, 66, 120, 174, 270)) {
    $source = Join-Path $frameDirectory (
        'frame-{0:D3}.bmp' -f $snapshotFrame
    )
    foreach ($destination in
        @(Get-ShowcasePngDestinations $snapshotFrame)) {
        Save-ShowcasePngCopy `
            -Source $source `
            -Destination $destination
    }
}

Restore-ShowcaseSystemAnimation
Restore-Settings
$script:settingsNeedRestore = $false
Restore-ShowcaseCleanEnvironment -Context $script:cleanContext
$restoreProof = Test-ShowcaseCleanEnvironmentRestored `
    -Context $script:cleanContext
$script:cleanNeedsRestore = $false

$frames = @(Get-ChildItem -LiteralPath $frameDirectory -Filter '*.bmp')
if ($frames.Count -ne $timeline.FrameCount) {
    throw (
        "Expected $($timeline.FrameCount) showcase frames, " +
        "found $($frames.Count)"
    )
}
if ($traceEvidence.Count -ne 3) {
    throw "Expected three adaptive trace samples, found $($traceEvidence.Count)"
}

$timing = Test-ShowcaseCaptureTiming `
    -TimestampsMilliseconds $captureTimestamps `
    -ExpectedFrames $timeline.FrameCount `
    -ExpectedDurationMilliseconds ($timeline.DurationSeconds * 1000)
$timing |
    ConvertTo-Json |
    Set-Content -LiteralPath (
        Join-Path $captureRoot 'showcase-timing.json'
    ) -Encoding UTF8
if (-not $timing.IsValid) {
    throw (
        "Showcase timing failed: frames=$($timing.FrameCount) " +
        "durationMs=$([Math]::Round($timing.DurationMilliseconds, 1)) " +
        "maxGapMs=$([Math]::Round($timing.MaximumGapMilliseconds, 1))"
    )
}

$tracePath = Join-Path $adaptiveDirectory 'palette-trace.txt'
$traceEvidence | Set-Content -LiteralPath $tracePath -Encoding UTF8

$centers = @{}
foreach ($evidence in $traceEvidence) {
    if ($evidence -notmatch
        '^(Cool|Warm|Mixed)\|.*stops=[0-9A-F]{6}/([0-9A-F]{6})/') {
        throw "Could not parse adaptive center color: $evidence"
    }
    $centers[$Matches[1]] = $Matches[2]
}

function Convert-HexColor([string]$Hex) {
    @(
        [Convert]::ToInt32($Hex.Substring(0, 2), 16),
        [Convert]::ToInt32($Hex.Substring(2, 2), 16),
        [Convert]::ToInt32($Hex.Substring(4, 2), 16)
    )
}

function Get-ColorDistance([string]$First, [string]$Second) {
    $a = Convert-HexColor $First
    $b = Convert-HexColor $Second
    [Math]::Sqrt(
        [Math]::Pow($a[0] - $b[0], 2) +
        [Math]::Pow($a[1] - $b[1], 2) +
        [Math]::Pow($a[2] - $b[2], 2))
}

$pairs = @(
    @('Cool', 'Warm'),
    @('Cool', 'Mixed'),
    @('Warm', 'Mixed')
)
foreach ($pair in $pairs) {
    $distance =
        Get-ColorDistance $centers[$pair[0]] $centers[$pair[1]]
    if ($distance -lt 12) {
        throw "Adaptive palettes are too similar: $($pair[0])/$($pair[1]) distance=$distance"
    }
}

& (Join-Path $PSScriptRoot 'verify-adaptive-pixels.ps1') `
    -InputDirectory $adaptiveDirectory

$result = [Collections.Generic.List[string]]::new()
$result.Add(
    "Captured $($timeline.FrameCount) real showcase frames at " +
    "$($timeline.FramesPerSecond) FPS")
$result.Add(
    "System animation restored=$script:systemAnimationOriginal")
$result.Add(
    "Timing durationMs=$([Math]::Round(
        $timing.DurationMilliseconds,
        1
    )) maxGapMs=$([Math]::Round(
        $timing.MaximumGapMilliseconds,
        1
    ))")
$result.Add(
    "Taskband restored SHA256=$($restoreProof.TaskbandSHA256)")
$result.Add("Backup retained=$($restoreProof.BackupRoot)")
foreach ($name in @('Cool', 'Warm', 'Mixed')) {
    $result.Add("$name center=$($centers[$name])")
}
$result | Set-Content -LiteralPath $OutputPath -Encoding UTF8
$result
