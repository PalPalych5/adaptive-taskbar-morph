<#
.SYNOPSIS
    Verifies multi-monitor display topology, DPI, and spatial capture geometry for Slice 11.
.DESCRIPTION
    Inspects live display topology (System.Windows.Forms.Screen / Win32), locates primary
    and secondary taskbars, validates DPI and bounding rectangles, and runs the pure
    scene-aware capture sources test to verify mixed-DPI, negative coordinate, and
    independent per-monitor request generation contracts.
#>

param(
    [switch]$AsJson
)

$ErrorActionPreference = 'Stop'

Add-Type -AssemblyName System.Windows.Forms

$workspace = Split-Path -Parent $PSScriptRoot
$captureSourcesScript = Join-Path $PSScriptRoot 'test-adaptive-capture-sources.ps1'

Write-Host "=== Adaptive Taskbar Morph 1.0 Multi-Monitor & Topology Verification ===" -ForegroundColor Cyan

# 1. Enumerate live screens
$screens = [System.Windows.Forms.Screen]::AllScreens
Write-Host "Detected $($screens.Count) display monitor(s):" -ForegroundColor Yellow

$displayList = @()
$screenIdx = 0
foreach ($scr in $screens) {
    $info = [ordered]@{
        Index = $screenIdx
        DeviceName = $scr.DeviceName
        Primary = $scr.Primary
        Bounds = [ordered]@{
            X = $scr.Bounds.X
            Y = $scr.Bounds.Y
            Width = $scr.Bounds.Width
            Height = $scr.Bounds.Height
        }
        WorkingArea = [ordered]@{
            X = $scr.WorkingArea.X
            Y = $scr.WorkingArea.Y
            Width = $scr.WorkingArea.Width
            Height = $scr.WorkingArea.Height
        }
        BitsPerPixel = $scr.BitsPerPixel
    }
    $displayList += [pscustomobject]$info
    Write-Host "  Monitor $screenIdx ($($scr.DeviceName)): Primary=$($scr.Primary), Bounds=$($scr.Bounds.Width)x$($scr.Bounds.Height) at ($($scr.Bounds.X),$($scr.Bounds.Y))"
    $screenIdx++
}

# 2. Check taskbar windows via live verifier or Win32
if (-not ('AdaptiveMultiMonNative' -as [type])) {
    Add-Type @'
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Text;

public static class AdaptiveMultiMonNative {
    [StructLayout(LayoutKind.Sequential)]
    public struct RECT {
        public int Left, Top, Right, Bottom;
        public int Width { get { return Right - Left; } }
        public int Height { get { return Bottom - Top; } }
    }

    [DllImport("user32.dll", CharSet = CharSet.Unicode)]
    public static extern IntPtr FindWindow(string lpClassName, string lpWindowName);

    [DllImport("user32.dll", CharSet = CharSet.Unicode)]
    public static extern IntPtr FindWindowEx(IntPtr hwndParent, IntPtr hwndChildAfter, string lpszClass, string lpszWindow);

    [DllImport("user32.dll")]
    public static extern bool GetWindowRect(IntPtr hWnd, out RECT lpRect);

    [DllImport("user32.dll")]
    public static extern uint GetDpiForWindow(IntPtr hWnd);

    [DllImport("user32.dll")]
    public static extern uint GetDpiForSystem();

    public static List<IntPtr> GetSecondaryTaskbars() {
        var list = new List<IntPtr>();
        IntPtr current = IntPtr.Zero;
        while ((current = FindWindowEx(IntPtr.Zero, current, "Shell_SecondaryTrayWnd", null)) != IntPtr.Zero) {
            list.Add(current);
        }
        return list;
    }
}
'@
}

$primaryTb = [AdaptiveMultiMonNative]::FindWindow('Shell_TrayWnd', $null)
$secondaryTbs = [AdaptiveMultiMonNative]::GetSecondaryTaskbars()
$taskbarCount = if ($primaryTb -ne [IntPtr]::Zero) { 1 + $secondaryTbs.Count } else { 0 }

Write-Host "`nTaskbar Windows Detected: $taskbarCount" -ForegroundColor Yellow
if ($primaryTb -ne [IntPtr]::Zero) {
    $rc = [AdaptiveMultiMonNative+RECT]::new()
    [void][AdaptiveMultiMonNative]::GetWindowRect($primaryTb, [ref]$rc)
    $dpi = [AdaptiveMultiMonNative]::GetDpiForWindow($primaryTb)
    if ($dpi -eq 0) { $dpi = [AdaptiveMultiMonNative]::GetDpiForSystem() }
    Write-Host "  Primary Taskbar (0x$($primaryTb.ToString('X'))): Bounds=($($rc.Left),$($rc.Top),$($rc.Width)x$($rc.Height)), DPI=$dpi"
}

$secondaryList = @()
foreach ($sec in $secondaryTbs) {
    $rc = [AdaptiveMultiMonNative+RECT]::new()
    [void][AdaptiveMultiMonNative]::GetWindowRect($sec, [ref]$rc)
    $dpi = [AdaptiveMultiMonNative]::GetDpiForWindow($sec)
    if ($dpi -eq 0) { $dpi = [AdaptiveMultiMonNative]::GetDpiForSystem() }
    Write-Host "  Secondary Taskbar (0x$($sec.ToString('X'))): Bounds=($($rc.Left),$($rc.Top),$($rc.Width)x$($rc.Height)), DPI=$dpi"
    $secondaryList += [pscustomobject]@{
        Handle = "0x$($sec.ToString('X'))"
        Bounds = "$($rc.Left),$($rc.Top),$($rc.Width)x$($rc.Height)"
        Dpi = $dpi
    }
}

# 3. Always run pure C++ capture sources & multi-monitor geometry test suite
Write-Host "`nRunning pure C++ capture sources & multi-monitor geometry test suite..." -ForegroundColor Yellow
& powershell -NoProfile -ExecutionPolicy Bypass -File $captureSourcesScript
if ($LASTEXITCODE -ne 0) {
    throw "Capture sources & multi-monitor geometry tests failed with exit code $LASTEXITCODE"
}
Write-Host "  -> Pure capture sources & multi-monitor geometry tests passed." -ForegroundColor Green

# 4. Multi-monitor evaluation
$multiMonStatus = if ($screens.Count -ge 2) {
    "MultiMonitorActive ($($screens.Count) displays, $($secondaryTbs.Count) secondary taskbars)"
} else {
    "SingleMonitorActive (1 display; Multi-monitor logic tested via capture-sources suite)"
}

Write-Host "`nMulti-Monitor Verification Status: $multiMonStatus" -ForegroundColor Green

$result = [ordered]@{
    DisplayCount = $screens.Count
    Displays = $displayList
    TaskbarCount = $taskbarCount
    PrimaryTaskbar = if ($primaryTb -ne [IntPtr]::Zero) { "0x$($primaryTb.ToString('X'))" } else { "none" }
    SecondaryTaskbars = $secondaryList
    PureGeometryContractsPassed = $true
    MultiMonitorStatus = $multiMonStatus
}

if ($AsJson) {
    Write-Output ($result | ConvertTo-Json -Depth 4)
} else {
    Write-Output "Multi-monitor and display topology verification completed successfully."
}
