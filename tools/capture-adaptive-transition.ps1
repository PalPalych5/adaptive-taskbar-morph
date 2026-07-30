$ErrorActionPreference = 'Stop'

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

Add-Type -AssemblyName PresentationFramework
Add-Type -AssemblyName System.Drawing
Add-Type -AssemblyName System.Windows.Forms

Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class AdaptiveTransitionCaptureNative {
    [DllImport("user32.dll")]
    public static extern bool SetProcessDPIAware();

}
'@

[AdaptiveTransitionCaptureNative]::SetProcessDPIAware() | Out-Null

$workspace = Split-Path -Parent $PSScriptRoot
$outputDirectory = Join-Path $workspace '.local\captures\transition'
$runtimeLog = 'C:\tmp\adaptive-taskbar-morph-runtime.log'
New-Item -ItemType Directory -Path $outputDirectory -Force | Out-Null
Get-ChildItem -LiteralPath $outputDirectory -Filter '*.png' |
    Remove-Item -Force

function Save-TaskbarFrame([int]$Index) {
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
        $path = Join-Path $outputDirectory ('frame-{0:D3}.png' -f $Index)
        $bitmap.Save($path, [System.Drawing.Imaging.ImageFormat]::Png)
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
$window.Title = 'Adaptive Taskbar Morph transition capture'
$window.Width = 1120
$window.Height = 620
$window.WindowStartupLocation =
    [Windows.WindowStartupLocation]::CenterScreen
$window.Background =
    [Windows.Media.BrushConverter]::new().ConvertFromString('#263248')
$window.ShowInTaskbar = $true
$shell = New-Object -ComObject Shell.Application

$frame = 0
$failure = $null
$timer = [Windows.Threading.DispatcherTimer]::new()
$timer.Interval = [TimeSpan]::FromMilliseconds(50)
$timer.Add_Tick({
    try {
        $script:frame++
        Save-TaskbarFrame $script:frame
        if ($script:frame -eq 18) {
            $script:window.WindowState = [Windows.WindowState]::Normal
            $script:window.Show()
            $script:window.Activate() | Out-Null
        }
        elseif ($script:frame -eq 42) {
            $script:window.WindowState = [Windows.WindowState]::Maximized
            $script:window.Activate() | Out-Null
        }
        elseif ($script:frame -ge 70) {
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
        $script:shell.UndoMinimizeALL()
        [Windows.Threading.Dispatcher]::CurrentDispatcher.
            BeginInvokeShutdown(
                [Windows.Threading.DispatcherPriority]::Background)
    }
})

$shell.MinimizeAll()
$timer.Start()
[Windows.Threading.Dispatcher]::Run()
[void][Runtime.InteropServices.Marshal]::FinalReleaseComObject($shell)

if ($failure) {
    throw $failure
}

$frames = @(Get-ChildItem -LiteralPath $outputDirectory -Filter '*.png')
if ($frames.Count -ne 70) {
    throw "Expected 70 transition frames, found $($frames.Count)"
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

Write-Output "Captured $($frames.Count) real transition frames"
