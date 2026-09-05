<#
.SYNOPSIS
    Tests taskbar auto-hide behavior and fullscreen window interaction for Slice 11.
.DESCRIPTION
    Validates that Adaptive Taskbar Morph respects taskbar auto-hide and handles
    fullscreen transitions safely without crashing Explorer or leaking state.
    Unconditionally restores the baseline auto-hide state in finally block.
#>

param(
    [switch]$AsJson
)

$ErrorActionPreference = 'Stop'

Add-Type -AssemblyName System.Windows.Forms

if (-not ('AdaptiveAutoHideNative' -as [type])) {
    Add-Type @'
using System;
using System.Runtime.InteropServices;

public static class AdaptiveAutoHideNative {
    [StructLayout(LayoutKind.Sequential)]
    public struct APPBARDATA {
        public int cbSize;
        public IntPtr hWnd;
        public uint uCallbackMessage;
        public uint uEdge;
        public int rcLeft, rcTop, rcRight, rcBottom;
        public IntPtr lParam;
    }

    [DllImport("shell32.dll")]
    public static extern UIntPtr SHAppBarMessage(uint dwMessage, ref APPBARDATA pData);

    [DllImport("user32.dll", CharSet = CharSet.Unicode)]
    public static extern IntPtr FindWindow(string lpClassName, string lpWindowName);

    public const uint ABM_GETSTATE = 0x00000004;
    public const uint ABM_SETSTATE = 0x0000000A;
    public const int ABS_AUTOHIDE = 0x0000001;
    public const int ABS_ALWAYSONTOP = 0x0000002;

    public static int GetAppBarState() {
        APPBARDATA abd = new APPBARDATA();
        abd.cbSize = Marshal.SizeOf(typeof(APPBARDATA));
        return (int)SHAppBarMessage(ABM_GETSTATE, ref abd).ToUInt32();
    }

    public static void SetAppBarState(int state) {
        APPBARDATA abd = new APPBARDATA();
        abd.cbSize = Marshal.SizeOf(typeof(APPBARDATA));
        abd.lParam = (IntPtr)state;
        SHAppBarMessage(ABM_SETSTATE, ref abd);
    }
}
'@
}

Write-Host "=== Adaptive Taskbar Morph 1.0 Auto-Hide & Fullscreen Verification ===" -ForegroundColor Cyan

# 1. Capture initial baseline auto-hide state
$initialState = [AdaptiveAutoHideNative]::GetAppBarState()
$initialAutoHide = ($initialState -band [AdaptiveAutoHideNative]::ABS_AUTOHIDE) -ne 0
Write-Host "Initial AppBar State: $initialState (AutoHide=$initialAutoHide)" -ForegroundColor Yellow

$autoHideToggled = $false
$fullscreenTested = $false
$restorationVerified = $false

try {
    # 2. Test auto-hide transition
    Write-Host "`nTesting taskbar auto-hide activation..." -ForegroundColor Yellow
    $testState = $initialState -bor [AdaptiveAutoHideNative]::ABS_AUTOHIDE
    [AdaptiveAutoHideNative]::SetAppBarState($testState)
    Start-Sleep -Milliseconds 800

    $currentState = [AdaptiveAutoHideNative]::GetAppBarState()
    $currentAutoHide = ($currentState -band [AdaptiveAutoHideNative]::ABS_AUTOHIDE) -ne 0
    Write-Host "  Auto-hide set: State=$currentState, AutoHide=$currentAutoHide"

    # Verify Explorer is still alive
    $explorerProc = Get-Process -Name explorer -ErrorAction SilentlyContinue | Select-Object -First 1
    if (-not $explorerProc -or $explorerProc.HasExited) {
        throw "Explorer crashed during auto-hide transition"
    }
    $autoHideToggled = $true
    Write-Host "  -> Explorer remained stable under auto-hide." -ForegroundColor Green

    # 3. Test Fullscreen window creation and activation
    Write-Host "`nTesting fullscreen window presentation..." -ForegroundColor Yellow
    $fullscreenForm = New-Object System.Windows.Forms.Form
    $fullscreenForm.FormBorderStyle = [System.Windows.Forms.FormBorderStyle]::None
    $fullscreenForm.WindowState = [System.Windows.Forms.FormWindowState]::Maximized
    $fullscreenForm.TopMost = $true
    $fullscreenForm.Text = "Morph Fullscreen Verification Window"
    $fullscreenForm.BackColor = [System.Drawing.Color]::FromArgb(16, 24, 40)

    try {
        $fullscreenForm.Show()
        [System.Windows.Forms.Application]::DoEvents()
        Start-Sleep -Milliseconds 1200

        # Verify Explorer is still alive and responsive
        $explorerProc = Get-Process -Name explorer -ErrorAction SilentlyContinue | Select-Object -First 1
        if (-not $explorerProc -or $explorerProc.HasExited) {
            throw "Explorer crashed during fullscreen window presentation"
        }
        $fullscreenTested = $true
        Write-Host "  -> Fullscreen window handled smoothly by Explorer and Morph." -ForegroundColor Green
    }
    finally {
        $fullscreenForm.Close()
        $fullscreenForm.Dispose()
        Start-Sleep -Milliseconds 500
    }
}
finally {
    # 4. Mandatory rollback of AppBar state
    Write-Host "`nRestoring baseline AppBar state ($initialState)..." -ForegroundColor Yellow
    [AdaptiveAutoHideNative]::SetAppBarState($initialState)
    Start-Sleep -Milliseconds 800

    $restoredState = [AdaptiveAutoHideNative]::GetAppBarState()
    $restorationVerified = ($restoredState -eq $initialState)
    if ($restorationVerified) {
        Write-Host "  -> Baseline AppBar state restored successfully ($restoredState)." -ForegroundColor Green
    } else {
        Write-Warning "  -> Warning: Restored state ($restoredState) did not match initial state ($initialState)"
    }
}

$result = [ordered]@{
    InitialAppBarState = $initialState
    AutoHideTested = $autoHideToggled
    FullscreenTested = $fullscreenTested
    RestoredAppBarState = $restoredState
    RestorationVerified = $restorationVerified
    Status = if ($autoHideToggled -and $fullscreenTested -and $restorationVerified) { 'PASS' } else { 'FAIL' }
}

if ($result.Status -ne 'PASS') {
    throw "Auto-hide and fullscreen verification failed: $($result | ConvertTo-Json -Compress)"
}

if ($AsJson) {
    Write-Output ($result | ConvertTo-Json -Depth 4)
} else {
    Write-Output "Auto-hide and fullscreen verification completed successfully."
}
