$ErrorActionPreference = 'Stop'

if (-not ('AdaptiveShowcaseCleanNative' -as [type])) {
    Add-Type @'
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;

[ComImport]
[Guid("56FDF344-FD6D-11D0-958A-006097C9A090")]
public class AdaptiveShowcaseTaskbarList {
}

[ComImport]
[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
[Guid("56FDF342-FD6D-11D0-958A-006097C9A090")]
public interface IAdaptiveShowcaseTaskbarList {
    void HrInit();
    void AddTab(IntPtr hWnd);
    void DeleteTab(IntPtr hWnd);
    void ActivateTab(IntPtr hWnd);
    void SetActiveAlt(IntPtr hWnd);
}

public static class AdaptiveShowcaseCleanNative {
    public delegate bool EnumWindowsProc(IntPtr hWnd, IntPtr lParam);

    [DllImport("user32.dll")]
    public static extern bool EnumWindows(
        EnumWindowsProc callback,
        IntPtr lParam);

    [DllImport("user32.dll")]
    public static extern bool IsWindowVisible(IntPtr hWnd);

    [DllImport("user32.dll")]
    public static extern uint GetWindowThreadProcessId(
        IntPtr hWnd,
        out uint processId);

    [DllImport("user32.dll")]
    public static extern bool ShowWindow(IntPtr hWnd, int command);

    [DllImport("user32.dll", EntryPoint = "GetWindowLongPtrW")]
    private static extern IntPtr GetWindowLongPtr(
        IntPtr hWnd,
        int index);

    [DllImport("user32.dll", EntryPoint = "SetWindowLongPtrW")]
    private static extern IntPtr SetWindowLongPtr(
        IntPtr hWnd,
        int index,
        IntPtr value);

    [DllImport("user32.dll", SetLastError = true)]
    private static extern bool SetWindowPos(
        IntPtr hWnd,
        IntPtr insertAfter,
        int x,
        int y,
        int width,
        int height,
        uint flags);

    [DllImport("user32.dll")]
    public static extern bool PostMessage(
        IntPtr hWnd,
        uint message,
        IntPtr wParam,
        IntPtr lParam);

    [DllImport("user32.dll")]
    public static extern void keybd_event(
        byte virtualKey,
        byte scanCode,
        uint flags,
        UIntPtr extraInfo);

    public static IntPtr[] VisibleWindowsForProcessNames(
        string[] processNames) {
        var wanted = new HashSet<string>(
            processNames,
            StringComparer.OrdinalIgnoreCase);
        var result = new List<IntPtr>();
        EnumWindows((hWnd, lParam) => {
            if (!IsWindowVisible(hWnd)) {
                return true;
            }
            uint processId;
            GetWindowThreadProcessId(hWnd, out processId);
            try {
                using (var process =
                    System.Diagnostics.Process.GetProcessById(
                        (int)processId)) {
                    if (wanted.Contains(process.ProcessName)) {
                        result.Add(hWnd);
                    }
                }
            }
            catch {
            }
            return true;
        }, IntPtr.Zero);
        return result.ToArray();
    }

    public static void SetTaskbarTabs(
        IntPtr[] windowHandles,
        bool visible) {
        var taskbar = (IAdaptiveShowcaseTaskbarList)
            new AdaptiveShowcaseTaskbarList();
        taskbar.HrInit();
        try {
            foreach (var hWnd in windowHandles) {
                if (hWnd == IntPtr.Zero) {
                    continue;
                }
                if (visible) {
                    taskbar.AddTab(hWnd);
                }
                else {
                    taskbar.DeleteTab(hWnd);
                }
            }
        }
        finally {
            Marshal.FinalReleaseComObject(taskbar);
        }
    }

    public static long GetExtendedStyle(IntPtr hWnd) {
        return GetWindowLongPtr(hWnd, -20).ToInt64();
    }

    public static void SetExtendedStyle(
        IntPtr hWnd,
        long style) {
        SetWindowLongPtr(hWnd, -20, new IntPtr(style));
        SetWindowPos(
            hWnd,
            IntPtr.Zero,
            0,
            0,
            0,
            0,
            0x0001 | 0x0002 | 0x0004 | 0x0020);
    }
}
'@
}

function Get-ShowcaseRegistryValueState {
    param(
        [Parameter(Mandatory)]
        [string]$Path,

        [Parameter(Mandatory)]
        [string]$Name
    )

    if (-not (Test-Path -LiteralPath $Path)) {
        return [pscustomobject]@{
            KeyExists = $false
            ValueExists = $false
            Value = $null
            Kind = $null
        }
    }

    $key = Get-Item -LiteralPath $Path
    try {
        $valueNames = @($key.GetValueNames())
        if ($valueNames -notcontains $Name) {
            return [pscustomobject]@{
                KeyExists = $true
                ValueExists = $false
                Value = $null
                Kind = $null
            }
        }
        return [pscustomobject]@{
            KeyExists = $true
            ValueExists = $true
            Value = $key.GetValue(
                $Name,
                $null,
                [Microsoft.Win32.RegistryValueOptions]::DoNotExpandEnvironmentNames)
            Kind = $key.GetValueKind($Name).ToString()
        }
    }
    finally {
        $key.Close()
    }
}

function Restore-ShowcaseRegistryValueState {
    param(
        [Parameter(Mandatory)]
        [string]$Path,

        [Parameter(Mandatory)]
        [string]$Name,

        [Parameter(Mandatory)]
        [object]$State
    )

    if ($State.ValueExists) {
        if (-not (Test-Path -LiteralPath $Path)) {
            New-Item -Path $Path -Force | Out-Null
        }
        $kind = [Microsoft.Win32.RegistryValueKind]::$($State.Kind)
        New-ItemProperty -LiteralPath $Path -Name $Name `
            -Value $State.Value -PropertyType $kind -Force | Out-Null
    }
    elseif (Test-Path -LiteralPath $Path) {
        Remove-ItemProperty -LiteralPath $Path -Name $Name `
            -ErrorAction SilentlyContinue
    }
}

function Invoke-ShowcaseRegExport {
    param(
        [Parameter(Mandatory)]
        [string]$Key,

        [Parameter(Mandatory)]
        [string]$Destination
    )

    $reg = Join-Path $env:windir 'System32\reg.exe'
    & $reg export $Key $Destination /y | Out-Null
    if ($LASTEXITCODE -ne 0 -or
        -not (Test-Path -LiteralPath $Destination -PathType Leaf)) {
        throw "Could not export registry key: $Key"
    }
}

function Invoke-ShowcaseRegImport {
    param(
        [Parameter(Mandatory)]
        [string]$Source
    )

    $reg = Join-Path $env:windir 'System32\reg.exe'
    & $reg import $Source | Out-Null
    if ($LASTEXITCODE -ne 0) {
        throw "Could not import registry backup: $Source"
    }
}

function Send-ShowcaseVirtualDesktopShortcut {
    param(
        [Parameter(Mandatory)]
        [ValidateSet('Create', 'Close')]
        [string]$Action
    )

    $keyUp = 0x0002
    $virtualKeyWindows = 0x5B
    $virtualKeyControl = 0x11
    $virtualKeyAction = if ($Action -eq 'Create') { 0x44 } else { 0x73 }

    [AdaptiveShowcaseCleanNative]::keybd_event(
        $virtualKeyWindows, 0, 0, [UIntPtr]::Zero)
    [AdaptiveShowcaseCleanNative]::keybd_event(
        $virtualKeyControl, 0, 0, [UIntPtr]::Zero)
    [AdaptiveShowcaseCleanNative]::keybd_event(
        $virtualKeyAction, 0, 0, [UIntPtr]::Zero)
    [AdaptiveShowcaseCleanNative]::keybd_event(
        $virtualKeyAction, 0, $keyUp, [UIntPtr]::Zero)
    [AdaptiveShowcaseCleanNative]::keybd_event(
        $virtualKeyControl, 0, $keyUp, [UIntPtr]::Zero)
    [AdaptiveShowcaseCleanNative]::keybd_event(
        $virtualKeyWindows, 0, $keyUp, [UIntPtr]::Zero)
}

function Get-ShowcaseProcessWindows {
    param(
        [Parameter(Mandatory)]
        [string[]]$ProcessNames
    )

    return @(
        [AdaptiveShowcaseCleanNative]::VisibleWindowsForProcessNames(
            $ProcessNames)
    )
}

function New-ShowcaseCleanEnvironmentContext {
    param(
        [Parameter(Mandatory)]
        [string]$Workspace
    )

    $timestamp = Get-Date -Format 'yyyyMMdd-HHmmss'
    $backupRoot =
        Join-Path $Workspace ".local\showcase-backups\$timestamp"
    $pinnedDirectory = Join-Path $env:APPDATA `
        'Microsoft\Internet Explorer\Quick Launch\User Pinned\TaskBar'

    return [pscustomobject]@{
        Workspace = $Workspace
        BackupRoot = $backupRoot
        PinnedDirectory = $pinnedDirectory
        PinnedBackupDirectory = Join-Path $backupRoot 'pinned'
        PinnedManifestPath = Join-Path $backupRoot 'pinned-manifest.json'
        TaskbandBackupPath = Join-Path $backupRoot 'taskband.reg'
        TaskbandRestoredPath = Join-Path $backupRoot 'taskband-restored.reg'
        TaskbandKey =
            'HKCU\Software\Microsoft\Windows\CurrentVersion\Explorer\Taskband'
        TaskbandRegistryPath =
            'Registry::HKEY_CURRENT_USER\Software\Microsoft\Windows' +
            '\CurrentVersion\Explorer\Taskband'
        AdvancedRegistryPath =
            'Registry::HKEY_CURRENT_USER\Software\Microsoft\Windows' +
            '\CurrentVersion\Explorer\Advanced'
        ClockModRegistryPath =
            'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine\Mods' +
            '\taskbar-clock-customization'
        FilterState = $null
        ClockState = $null
        OriginalPinnedManifest = $null
        BackupComplete = $false
        PinsChanged = $false
        DesktopCreated = $false
        ClockChanged = $false
        FilterChanged = $false
        CreatedWindowHandles = @()
        HiddenTaskbarHandles = @()
        HiddenTaskbarStyles = @()
    }
}

function Backup-ShowcaseCleanEnvironment {
    param(
        [Parameter(Mandatory)]
        [object]$Context
    )

    if (-not (Test-Path -LiteralPath $Context.PinnedDirectory `
            -PathType Container)) {
        throw "Pinned taskbar directory is missing: " +
            $Context.PinnedDirectory
    }

    New-Item -ItemType Directory -Path $Context.BackupRoot -Force |
        Out-Null
    New-Item -ItemType Directory -Path `
        $Context.PinnedBackupDirectory -Force | Out-Null

    $Context.OriginalPinnedManifest =
        @(New-ShowcaseDirectoryManifest -Path $Context.PinnedDirectory)
    $Context.OriginalPinnedManifest |
        ConvertTo-Json -Depth 4 |
        Set-Content -LiteralPath $Context.PinnedManifestPath -Encoding UTF8
    Get-ChildItem -LiteralPath $Context.PinnedDirectory -Force |
        Copy-Item -Destination $Context.PinnedBackupDirectory `
            -Recurse -Force

    Invoke-ShowcaseRegExport `
        -Key $Context.TaskbandKey `
        -Destination $Context.TaskbandBackupPath
    $Context.FilterState = Get-ShowcaseRegistryValueState `
        -Path $Context.AdvancedRegistryPath `
        -Name 'VirtualDesktopTaskbarFilter'
    $Context.ClockState = Get-ShowcaseRegistryValueState `
        -Path $Context.ClockModRegistryPath `
        -Name 'Disabled'

    $backupPinnedManifest =
        @(New-ShowcaseDirectoryManifest `
            -Path $Context.PinnedBackupDirectory)
    if (
        ($Context.OriginalPinnedManifest | ConvertTo-Json -Depth 4) -ne
        ($backupPinnedManifest | ConvertTo-Json -Depth 4)
    ) {
        throw 'Pinned shortcut backup verification failed'
    }
    if ((Get-Item -LiteralPath $Context.TaskbandBackupPath).Length -eq 0) {
        throw 'Taskband registry backup is empty'
    }

    $Context.BackupComplete = $true
}

function Invoke-ShowcaseTaskbarUnpin {
    param(
        [Parameter(Mandatory)]
        [object]$Context,

        [Parameter(Mandatory)]
        [string[]]$ShortcutNames
    )

    $shell = New-Object -ComObject Shell.Application
    try {
        $folder = $shell.Namespace($Context.PinnedDirectory)
        $existingShortcuts = @(
            $ShortcutNames |
                Where-Object {
                    Test-Path -LiteralPath (
                        Join-Path $Context.PinnedDirectory $_
                    ) -PathType Leaf
                }
        )
        if ($existingShortcuts.Count -gt 0) {
            $Context.PinsChanged = $true
        }
        foreach ($shortcutName in $ShortcutNames) {
            $path = Join-Path $Context.PinnedDirectory $shortcutName
            if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
                continue
            }
            $item = $folder.ParseName($shortcutName)
            if (-not $item) {
                throw "Could not resolve pinned shortcut: $shortcutName"
            }
            $item.InvokeVerb('taskbarunpin')
        }
    }
    finally {
        if ($shell) {
            [void][Runtime.InteropServices.Marshal]::FinalReleaseComObject(
                $shell)
        }
    }

    for ($attempt = 0; $attempt -lt 40; $attempt++) {
        $remaining = @(
            $ShortcutNames |
                Where-Object {
                    Test-Path -LiteralPath (
                        Join-Path $Context.PinnedDirectory $_
                    )
                }
        )
        if ($remaining.Count -eq 0) {
            return
        }
        Start-Sleep -Milliseconds 100
    }
    throw 'Private taskbar pins did not disappear'
}

function Start-ShowcaseNeutralWindows {
    param(
        [Parameter(Mandatory)]
        [object]$Context
    )

    $processNames = @('msedge')
    $before = @(Get-ShowcaseProcessWindows -ProcessNames $processNames)
    $beforeEdge = @(
        Get-ShowcaseProcessWindows -ProcessNames @('msedge')
    )
    $newHandles = @()
    try {
        $explorer = Join-Path $env:windir 'explorer.exe'
        Start-Process $explorer `
            -ArgumentList 'shell:AppsFolder\MSEdge'

        for ($attempt = 0; $attempt -lt 80; $attempt++) {
            Start-Sleep -Milliseconds 100
            $after = @(
                Get-ShowcaseProcessWindows -ProcessNames $processNames
            )
            $newHandles = @(
                $after |
                    Where-Object { $before -notcontains $_ }
            )
            $Context.CreatedWindowHandles = $newHandles
            $newEdgeHandles = @(
                Get-ShowcaseProcessWindows -ProcessNames @('msedge') |
                    Where-Object { $beforeEdge -notcontains $_ }
            )
            if ($newEdgeHandles.Count -ge 1) {
                break
            }
        }
    }
    catch {
        $after = @(
            Get-ShowcaseProcessWindows -ProcessNames $processNames
        )
        $Context.CreatedWindowHandles = @(
            $after |
                Where-Object { $before -notcontains $_ }
        )
        throw
    }
    $newEdgeHandles = @(
        Get-ShowcaseProcessWindows -ProcessNames @('msedge') |
            Where-Object { $beforeEdge -notcontains $_ }
    )
    if ($newEdgeHandles.Count -lt 1) {
        throw 'Microsoft Edge did not create a neutral window'
    }

    foreach ($handle in $newHandles) {
        [AdaptiveShowcaseCleanNative]::ShowWindow($handle, 6) |
            Out-Null
    }
    $Context.CreatedWindowHandles = $newHandles
}

function Hide-ShowcasePrivateTaskbarWindows {
    param(
        [Parameter(Mandatory)]
        [object]$Context
    )

    $privateProcessNames = @(
        'chrome',
        'Telegram',
        'ChatGPT',
        'Happ'
    )
    $handles = @(
        Get-ShowcaseProcessWindows -ProcessNames $privateProcessNames
    )
    if ($handles.Count -eq 0) {
        return
    }

    $savedStyles = @(
        foreach ($handle in $handles) {
            $style =
                [AdaptiveShowcaseCleanNative]::GetExtendedStyle($handle)
            [pscustomobject]@{
                Handle = $handle
                Style = $style
            }
            $hiddenStyle = ($style -bor 0x80) -band (-bnot 0x40000)
            [AdaptiveShowcaseCleanNative]::SetExtendedStyle(
                $handle,
                $hiddenStyle)
        }
    )
    [AdaptiveShowcaseCleanNative]::SetTaskbarTabs($handles, $false)
    $Context.HiddenTaskbarHandles = $handles
    $Context.HiddenTaskbarStyles = $savedStyles
    Start-Sleep -Milliseconds 300
}

function Restore-ShowcasePrivateTaskbarWindows {
    param(
        [Parameter(Mandatory)]
        [object]$Context
    )

    $handles = @($Context.HiddenTaskbarHandles)
    if ($handles.Count -eq 0) {
        return
    }

    foreach ($savedStyle in @($Context.HiddenTaskbarStyles)) {
        [AdaptiveShowcaseCleanNative]::SetExtendedStyle(
            [IntPtr]$savedStyle.Handle,
            [long]$savedStyle.Style)
        $restoredStyle =
            [AdaptiveShowcaseCleanNative]::GetExtendedStyle(
                [IntPtr]$savedStyle.Handle)
        if ($restoredStyle -ne [long]$savedStyle.Style) {
            throw "Taskbar window style was not restored for HWND " +
                $savedStyle.Handle
        }
    }
    [AdaptiveShowcaseCleanNative]::SetTaskbarTabs($handles, $true)
    $Context.HiddenTaskbarHandles = @()
    $Context.HiddenTaskbarStyles = @()
    Start-Sleep -Milliseconds 300
}

function Enter-ShowcaseCleanEnvironment {
    param(
        [Parameter(Mandatory)]
        [object]$Context,

        [ValidateSet(
            'None',
            'AfterBackup',
            'AfterPins',
            'AfterDesktop',
            'AfterNeutralApps'
        )]
        [string]$FaultStage = 'None'
    )

    Backup-ShowcaseCleanEnvironment -Context $Context
    if ($FaultStage -eq 'AfterBackup') {
        throw 'Injected showcase fault after backup'
    }

    New-ItemProperty -LiteralPath $Context.AdvancedRegistryPath `
        -Name 'VirtualDesktopTaskbarFilter' -PropertyType DWord `
        -Value 1 -Force | Out-Null
    $Context.FilterChanged = $true

    if ($Context.ClockState.ValueExists -and
        [int]$Context.ClockState.Value -eq 0) {
        New-ItemProperty -LiteralPath $Context.ClockModRegistryPath `
            -Name 'Disabled' -PropertyType DWord -Value 1 -Force |
            Out-Null
        $Context.ClockChanged = $true
    }

    Invoke-ShowcaseTaskbarUnpin `
        -Context $Context `
        -ShortcutNames @('Google Chrome.lnk', 'Telegram.lnk')
    if ($FaultStage -eq 'AfterPins') {
        throw 'Injected showcase fault after pins'
    }

    Send-ShowcaseVirtualDesktopShortcut -Action Create
    $Context.DesktopCreated = $true
    Start-Sleep -Milliseconds 1200
    Hide-ShowcasePrivateTaskbarWindows -Context $Context
    if ($FaultStage -eq 'AfterDesktop') {
        throw 'Injected showcase fault after desktop'
    }

    Start-ShowcaseNeutralWindows -Context $Context
    if ($FaultStage -eq 'AfterNeutralApps') {
        throw 'Injected showcase fault after neutral apps'
    }
}

function Stop-ShowcaseCreatedWindows {
    param(
        [Parameter(Mandatory)]
        [object]$Context
    )

    foreach ($handle in @($Context.CreatedWindowHandles)) {
        if ($handle -and $handle -ne [IntPtr]::Zero) {
            [AdaptiveShowcaseCleanNative]::PostMessage(
                $handle,
                0x0010,
                [IntPtr]::Zero,
                [IntPtr]::Zero) | Out-Null
        }
    }
    if ($Context.CreatedWindowHandles.Count -gt 0) {
        Start-Sleep -Milliseconds 600
    }
}

function Restart-ShowcaseExplorer {
    Get-Process -Name explorer -ErrorAction SilentlyContinue |
        Stop-Process -Force
    Start-Sleep -Milliseconds 1200
    if (-not (Get-Process -Name explorer -ErrorAction SilentlyContinue)) {
        Start-Process (Join-Path $env:windir 'explorer.exe')
    }
    for ($attempt = 0; $attempt -lt 80; $attempt++) {
        if (Get-Process -Name explorer -ErrorAction SilentlyContinue) {
            Start-Sleep -Milliseconds 800
            return
        }
        Start-Sleep -Milliseconds 100
    }
    throw 'Explorer did not restart after Taskband restore'
}

function Restore-ShowcaseCleanEnvironment {
    param(
        [Parameter(Mandatory)]
        [object]$Context
    )

    if (-not $Context.BackupComplete) {
        return
    }

    Stop-ShowcaseCreatedWindows -Context $Context
    if ($Context.DesktopCreated) {
        Send-ShowcaseVirtualDesktopShortcut -Action Close
        Start-Sleep -Milliseconds 900
        $Context.DesktopCreated = $false
    }
    Restore-ShowcasePrivateTaskbarWindows -Context $Context

    Restore-ShowcaseRegistryValueState `
        -Path $Context.AdvancedRegistryPath `
        -Name 'VirtualDesktopTaskbarFilter' `
        -State $Context.FilterState
    Restore-ShowcaseRegistryValueState `
        -Path $Context.ClockModRegistryPath `
        -Name 'Disabled' `
        -State $Context.ClockState

    $resolvedPinned =
        (Resolve-Path -LiteralPath $Context.PinnedDirectory).Path
    $expectedPinnedRoot = (
        Join-Path $env:APPDATA `
            'Microsoft\Internet Explorer\Quick Launch\User Pinned\TaskBar'
    )
    if ($resolvedPinned -ne $expectedPinnedRoot) {
        throw "Refusing to restore unexpected pinned directory: " +
            $resolvedPinned
    }

    if ($Context.PinsChanged) {
        Get-ChildItem -LiteralPath $Context.PinnedDirectory -Force |
            Remove-Item -Recurse -Force
        Get-ChildItem -LiteralPath $Context.PinnedBackupDirectory -Force |
            Copy-Item -Destination $Context.PinnedDirectory `
                -Recurse -Force
        Invoke-ShowcaseRegImport -Source $Context.TaskbandBackupPath
        Restart-ShowcaseExplorer
    }
}

function Test-ShowcaseCleanEnvironmentRestored {
    param(
        [Parameter(Mandatory)]
        [object]$Context
    )

    if (-not $Context.BackupComplete) {
        throw 'Showcase environment backup was never completed'
    }
    if (-not (
        Test-ShowcaseDirectoryManifest `
            -Path $Context.PinnedDirectory `
            -Manifest $Context.OriginalPinnedManifest
    )) {
        throw "Pinned taskbar shortcuts were not restored. Backup: " +
            $Context.BackupRoot
    }

    $filter = Get-ShowcaseRegistryValueState `
        -Path $Context.AdvancedRegistryPath `
        -Name 'VirtualDesktopTaskbarFilter'
    if (
        $filter.ValueExists -ne $Context.FilterState.ValueExists -or
        ($filter.ValueExists -and
            [int]$filter.Value -ne [int]$Context.FilterState.Value)
    ) {
        throw "Virtual desktop taskbar filter was not restored. Backup: " +
            $Context.BackupRoot
    }

    $clock = Get-ShowcaseRegistryValueState `
        -Path $Context.ClockModRegistryPath `
        -Name 'Disabled'
    if (
        $clock.ValueExists -ne $Context.ClockState.ValueExists -or
        ($clock.ValueExists -and
            [int]$clock.Value -ne [int]$Context.ClockState.Value)
    ) {
        throw "Taskbar clock mod state was not restored. Backup: " +
            $Context.BackupRoot
    }

    Invoke-ShowcaseRegExport `
        -Key $Context.TaskbandKey `
        -Destination $Context.TaskbandRestoredPath
    $originalHash =
        Get-ShowcaseFileHash -Path $Context.TaskbandBackupPath
    $restoredHash =
        Get-ShowcaseFileHash -Path $Context.TaskbandRestoredPath
    if ($originalHash -ne $restoredHash) {
        throw "Taskband registry differs after restore. Backup: " +
            $Context.BackupRoot
    }

    return [pscustomobject]@{
        Restored = $true
        BackupRoot = $Context.BackupRoot
        TaskbandSHA256 = $restoredHash
    }
}
