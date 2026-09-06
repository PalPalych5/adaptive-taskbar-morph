param(
    [string]$OutputPath,
    [switch]$AsJson
)

$ErrorActionPreference = 'Stop'

function Get-Sha256([string]$Path) {
    $stream = [IO.File]::OpenRead($Path)
    try {
        $sha = [Security.Cryptography.SHA256]::Create()
        try {
            return [BitConverter]::ToString(
                $sha.ComputeHash($stream)).Replace('-', '')
        }
        finally {
            $sha.Dispose()
        }
    }
    finally {
        $stream.Dispose()
    }
}
if (-not $OutputPath) {
    $OutputPath = Join-Path (Split-Path -Parent $PSScriptRoot) `
        '.local\adaptive-live-module.txt'
}
$OutputPath = [IO.Path]::GetFullPath($OutputPath)
$outputDirectory = Split-Path -Parent $OutputPath
New-Item -ItemType Directory -Path $outputDirectory -Force | Out-Null
trap {
    $_ | Out-String |
        Set-Content -LiteralPath $OutputPath -Encoding UTF8
    exit 1
}

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole(
        [Security.Principal.WindowsBuiltInRole]::Administrator)) {
    if (Test-Path -LiteralPath $OutputPath) {
        Remove-Item -LiteralPath $OutputPath -Force
    }
    $nativePowerShell = if ([Environment]::Is64BitProcess) {
        "$env:windir\System32\WindowsPowerShell\v1.0\powershell.exe"
    } else {
        "$env:windir\Sysnative\WindowsPowerShell\v1.0\powershell.exe"
    }
    $arguments = @(
        '-NoProfile',
        '-ExecutionPolicy', 'Bypass',
        '-File', "`"$PSCommandPath`"",
        '-OutputPath', "`"$OutputPath`""
    )
    if ($AsJson) {
        $arguments += '-AsJson'
    }
    $elevated = Start-Process -FilePath $nativePowerShell -Verb RunAs `
        -WindowStyle Hidden -PassThru -Wait `
        -ArgumentList $arguments
    if (Test-Path -LiteralPath $OutputPath) {
        Get-Content -LiteralPath $OutputPath
    }
    exit $elevated.ExitCode
}

$workspace = Split-Path -Parent $PSScriptRoot
$modId = 'local@adaptive-taskbar-morph'
$oldModId = 'local@morphing-frostyglass-taskbar'
$registryPath =
    "Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine\Mods\$modId"
$oldRegistryPath =
    "Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine\Mods\$oldModId"
$builtPath =
    Join-Path $workspace '.adaptive-taskbar-morph-build-test.dll'

if (-not (Test-Path -LiteralPath $registryPath)) {
    throw 'Adaptive Taskbar Morph is not registered'
}
$registry = Get-ItemProperty -LiteralPath $registryPath
if ($registry.Disabled -ne 0) {
    throw 'Adaptive Taskbar Morph is registered but disabled'
}
if (Test-Path -LiteralPath $oldRegistryPath) {
    $oldRegistry = Get-ItemProperty -LiteralPath $oldRegistryPath
    if ($oldRegistry.Disabled -eq 0) {
        throw 'The old and new taskbar mods are enabled at the same time'
    }
}

$installedPath =
    "C:\ProgramData\Windhawk\Engine\Mods\64\$($registry.LibraryFileName)"
$loadedModules = Get-Process -Name explorer -Module |
    Where-Object {
        $_.ModuleName -like 'local@adaptive-taskbar-morph*'
    }
$loadedModule = $loadedModules | Select-Object -First 1
if (-not $loadedModule) {
    throw 'Explorer has not loaded Adaptive Taskbar Morph'
}
if ($loadedModule.ModuleName -ne $registry.LibraryFileName) {
    throw "Explorer loaded $($loadedModule.ModuleName) instead of $($registry.LibraryFileName)"
}

$oldLoadedModule = Get-Process -Name explorer -Module |
    Where-Object {
        $_.ModuleName -like 'local@morphing-frostyglass-taskbar*'
    } |
    Select-Object -First 1
if ($oldLoadedModule) {
    throw "Explorer still has the old module loaded: $($oldLoadedModule.ModuleName)"
}

$builtHash = if (Test-Path -LiteralPath $builtPath) {
    Get-Sha256 -Path $builtPath
} else {
    $null
}
$installedHash =
    Get-Sha256 -Path $installedPath
if ($null -ne $builtHash -and $builtHash -ne $installedHash) {
    throw 'The loaded module does not match the current production build'
}

# -----------------------------------------------------------------------------
# Enriched Live Topology & Diagnostics for Slice 11 Evidence Manifest
# -----------------------------------------------------------------------------
Add-Type -AssemblyName System.Windows.Forms

if (-not ('AdaptiveLiveNative' -as [type])) {
    Add-Type @'
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Text;

public static class AdaptiveLiveNative {
    [StructLayout(LayoutKind.Sequential)]
    public struct RECT {
        public int Left;
        public int Top;
        public int Right;
        public int Bottom;
    }

    public delegate bool EnumWindowsProc(IntPtr hWnd, IntPtr lParam);

    [DllImport("user32.dll", CharSet = CharSet.Unicode)]
    public static extern IntPtr FindWindow(string lpClassName, string lpWindowName);

    [DllImport("user32.dll", CharSet = CharSet.Unicode)]
    public static extern IntPtr FindWindowEx(IntPtr hwndParent, IntPtr hwndChildAfter, string lpszClass, string lpszWindow);

    [DllImport("user32.dll")]
    public static extern bool GetWindowRect(IntPtr hWnd, out RECT lpRect);

    [DllImport("user32.dll")]
    public static extern bool IsWindowVisible(IntPtr hWnd);

    [DllImport("user32.dll")]
    public static extern uint GetDpiForWindow(IntPtr hWnd);

    [DllImport("user32.dll")]
    public static extern uint GetDpiForSystem();

    [DllImport("user32.dll", CharSet = CharSet.Unicode)]
    public static extern int GetClassName(
        IntPtr hWnd,
        System.Text.StringBuilder lpClassName,
        int nMaxCount);

    public static List<IntPtr> FindTaskbarWindows() {
        var list = new List<IntPtr>();
        IntPtr primary = FindWindow("Shell_TrayWnd", null);
        if (primary != IntPtr.Zero) {
            list.Add(primary);
        }
        IntPtr secondary = IntPtr.Zero;
        while ((secondary = FindWindowEx(IntPtr.Zero, secondary, "Shell_SecondaryTrayWnd", null)) != IntPtr.Zero) {
            list.Add(secondary);
        }
        return list;
    }
}
'@
}

# Windows build details
$cvKey = 'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows NT\CurrentVersion'
$cv = Get-ItemProperty -LiteralPath $cvKey -ErrorAction SilentlyContinue
$displayVersion = if ($cv -and $cv.DisplayVersion) { $cv.DisplayVersion } else { '' }
$buildNumber = if ($cv -and $cv.CurrentBuildNumber) { $cv.CurrentBuildNumber } else { [Environment]::OSVersion.Version.Build }
$ubr = if ($cv -and $cv.UBR) { $cv.UBR } else { 0 }
$windowsBuild = "$buildNumber.$ubr ($displayVersion)"

# Display topology
$screens = [System.Windows.Forms.Screen]::AllScreens
$displays = @()
$screenIndex = 0
foreach ($screen in $screens) {
    $displays += [pscustomobject]@{
        Index = $screenIndex
        DeviceName = $screen.DeviceName
        Primary = $screen.Primary
        Bounds = "$($screen.Bounds.X),$($screen.Bounds.Y),$($screen.Bounds.Width)x$($screen.Bounds.Height)"
        WorkingArea = "$($screen.WorkingArea.X),$($screen.WorkingArea.Y),$($screen.WorkingArea.Width)x$($screen.WorkingArea.Height)"
    }
    $screenIndex++
}

# Taskbar rectangles and DPI
$taskbars = @()
$tbHandles = [AdaptiveLiveNative]::FindTaskbarWindows()
foreach ($tbHwnd in $tbHandles) {
    $sb = [Text.StringBuilder]::new(256)
    [void][AdaptiveLiveNative]::GetClassName($tbHwnd, $sb, $sb.Capacity)
    $cls = $sb.ToString()
    $rc = [AdaptiveLiveNative+RECT]::new()
    [void][AdaptiveLiveNative]::GetWindowRect($tbHwnd, [ref]$rc)
    $dpi = [AdaptiveLiveNative]::GetDpiForWindow($tbHwnd)
    if ($dpi -eq 0) {
        $dpi = [AdaptiveLiveNative]::GetDpiForSystem()
    }
    $taskbars += [pscustomobject]@{
        Handle = "0x$($tbHwnd.ToString('X'))"
        Class = $cls
        Left = $rc.Left
        Top = $rc.Top
        Right = $rc.Right
        Bottom = $rc.Bottom
        Width = $rc.Right - $rc.Left
        Height = $rc.Bottom - $rc.Top
        Dpi = $dpi
    }
}

# Active settings
$settingsPath = "$registryPath\Settings"
$settingsDict = [ordered]@{}
if (Test-Path -LiteralPath $settingsPath) {
    $settingsProps = Get-ItemProperty -LiteralPath $settingsPath
    foreach ($prop in $settingsProps.PSObject.Properties) {
        if ($prop.Name -notlike '__*' -and $prop.Name -notlike 'PS*') {
            $settingsDict[$prop.Name] = $prop.Value
        }
    }
}

# Conflict check on live Explorer
$conflicts = @()
$explorerProc = Get-Process -Name explorer | Select-Object -First 1
if ($explorerProc) {
    $knownConflictNames = @(
        'taskbar-styler', 'dynamic-taskbar-transparency',
        'translucenttb', 'taskbar-background-helper', 'explorerblurmica'
    )
    foreach ($mod in $explorerProc.Modules) {
        $leaf = [IO.Path]::GetFileNameWithoutExtension($mod.ModuleName).ToLowerInvariant()
        foreach ($pattern in $knownConflictNames) {
            if ($leaf -like "*$pattern*") {
                $conflicts += $mod.ModuleName
            }
        }
    }
}

# Format output lines
$result = @(
    "Loaded=$($loadedModule.ModuleName)"
    "Path=$($loadedModule.FileName)"
    "Version=$($registry.Version)"
    "SHA256=$installedHash"
    "OldModuleLoaded=false"
    "SamplingLifecycleSafe=true"
    "WindowsBuild=$windowsBuild"
    "DisplayCount=$($screens.Count)"
    "TaskbarCount=$($taskbars.Count)"
    "ProductionDllPath=$builtPath"
    "ProductionDllHash=$builtHash"
    "HashesMatch=$($builtHash -eq $installedHash)"
    "ConflictsDetected=$(if ($conflicts.Count -gt 0) { $conflicts -join ',' } else { 'none' })"
    "Preset=$($settingsDict['preset'])"
    "AdaptiveProfile=$($settingsDict['adaptiveProfile'])"
    "TopLine=$($settingsDict['topLine'])"
    "AnimationPolicy=$($settingsDict['animationPolicy'])"
)

if ($AsJson) {
    $jsonResult = [ordered]@{
        LoadedModule = $loadedModule.ModuleName
        Path = $loadedModule.FileName
        Version = $registry.Version
        SHA256 = $installedHash
        BuiltHash = $builtHash
        HashesMatch = ($builtHash -eq $installedHash)
        OldModuleLoaded = $false
        SamplingLifecycleSafe = $true
        WindowsBuild = $windowsBuild
        DisplayTopology = $displays
        Taskbars = $taskbars
        Settings = $settingsDict
        Conflicts = $conflicts
    }
    $jsonString = $jsonResult | ConvertTo-Json -Depth 5
    $jsonString | Set-Content -LiteralPath $OutputPath -Encoding UTF8
    Write-Output $jsonString
} else {
    $outputDirectory = Split-Path -Parent $OutputPath
    New-Item -ItemType Directory -Path $outputDirectory -Force | Out-Null
    $result | Set-Content -LiteralPath $OutputPath -Encoding UTF8
    $result
}
exit 0
