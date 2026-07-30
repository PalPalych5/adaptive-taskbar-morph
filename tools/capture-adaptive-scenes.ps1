$ErrorActionPreference = 'Stop'

Add-Type -AssemblyName PresentationFramework
Add-Type -AssemblyName System.Drawing
Add-Type -AssemblyName System.Windows.Forms

Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class AdaptiveSceneCaptureNative {
    [DllImport("user32.dll")]
    public static extern bool SetProcessDPIAware();

    [DllImport("user32.dll")]
    public static extern void keybd_event(
        byte virtualKey, byte scanCode, uint flags, UIntPtr extraInfo);
}
'@

[AdaptiveSceneCaptureNative]::SetProcessDPIAware() | Out-Null

$workspace = Split-Path -Parent $PSScriptRoot
$outputDirectory = Join-Path $workspace '.local\captures'
$runtimeLog = 'C:\tmp\adaptive-taskbar-morph-runtime.log'
New-Item -ItemType Directory -Path $outputDirectory -Force | Out-Null

function Send-WinD {
    [AdaptiveSceneCaptureNative]::keybd_event(
        0x5B, 0, 0, [UIntPtr]::Zero)
    [AdaptiveSceneCaptureNative]::keybd_event(
        0x44, 0, 0, [UIntPtr]::Zero)
    [AdaptiveSceneCaptureNative]::keybd_event(
        0x44, 0, 2, [UIntPtr]::Zero)
    [AdaptiveSceneCaptureNative]::keybd_event(
        0x5B, 0, 2, [UIntPtr]::Zero)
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

$logLineCount =
    if (Test-Path -LiteralPath $runtimeLog) {
        @(Get-Content -LiteralPath $runtimeLog).Count
    } else {
        0
    }

$window = [Windows.Window]::new()
$window.Title = 'Adaptive Taskbar Morph runtime capture'
$window.Width = 1120
$window.Height = 620
$window.WindowStartupLocation =
    [Windows.WindowStartupLocation]::CenterScreen
$window.Background =
    [Windows.Media.BrushConverter]::new().ConvertFromString('#263248')
$window.ShowInTaskbar = $true

$phase = 0
$failure = $null
$captures = [Collections.Generic.List[string]]::new()
$timer = [Windows.Threading.DispatcherTimer]::new()
$timer.Interval = [TimeSpan]::FromMilliseconds(2400)
$timer.Add_Tick({
    try {
        $script:phase++
        switch ($script:phase) {
            1 {
                $script:captures.Add(
                    (Save-TaskbarCapture 'desktop'))
                $script:window.WindowState =
                    [Windows.WindowState]::Normal
                $script:window.Show()
                $script:window.Activate() | Out-Null
            }
            2 {
                $script:captures.Add(
                    (Save-TaskbarCapture 'windowed'))
                $script:window.WindowState =
                    [Windows.WindowState]::Maximized
                $script:window.Activate() | Out-Null
            }
            3 {
                $script:captures.Add(
                    (Save-TaskbarCapture 'maximized'))
                $script:window.Close()
                Send-WinD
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
        Send-WinD
        [Windows.Threading.Dispatcher]::CurrentDispatcher.
            BeginInvokeShutdown(
                [Windows.Threading.DispatcherPriority]::Background)
    }
})

Send-WinD
$timer.Start()
[Windows.Threading.Dispatcher]::Run()

if ($failure) {
    throw $failure
}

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
foreach ($expected in @('scene=0 mode=0', 'scene=1 mode=0', 'scene=2 mode=1')) {
    if (-not ($newLogLines -match [regex]::Escape($expected))) {
        throw "Runtime trace is missing expected transition: $expected"
    }
}

$captures

