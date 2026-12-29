param(
    [int]$IdleSeconds = 12,
    [int]$SettleSeconds = 8,
    [switch]$AsJson,
    [switch]$SkipRapidSwitches
)

$ErrorActionPreference = 'Stop'
$workspace = Split-Path -Parent $PSScriptRoot
$outputPath = Join-Path $workspace '.local\adaptive-performance.txt'
$jsonOutputPath = Join-Path $workspace '.local\adaptive-performance.json'
$rapidSwitchScript = Join-Path $PSScriptRoot 'test-rapid-switches.ps1'

if (-not ('AdaptivePerformanceNative' -as [type])) {
    Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class AdaptivePerformanceNative {
    [DllImport("kernel32.dll", SetLastError = true)]
    public static extern IntPtr OpenProcess(
        uint processAccess, bool inheritHandle, uint processId);

    [DllImport("kernel32.dll", SetLastError = true)]
    public static extern bool CloseHandle(IntPtr handle);

    [DllImport("user32.dll")]
    public static extern uint GetGuiResources(IntPtr process, uint flags);
}
'@
}

function Get-ExplorerSample {
    $process = Get-Process -Name explorer |
        Sort-Object StartTime -Descending |
        Select-Object -First 1
    if ($null -eq $process) {
        throw 'Explorer process was not found'
    }

    $queryLimitedInformation = [uint32]0x1000
    $processHandle = [AdaptivePerformanceNative]::OpenProcess(
        $queryLimitedInformation, $false, [uint32]$process.Id)
    if ($processHandle -eq [IntPtr]::Zero) {
        $errorCode = [Runtime.InteropServices.Marshal]::GetLastWin32Error()
        throw "Cannot open Explorer process $($process.Id): Win32 error $errorCode"
    }

    try {
        [pscustomobject]@{
            Time = Get-Date
            Pid = $process.Id
            CpuMilliseconds = $process.TotalProcessorTime.TotalMilliseconds
            PrivateBytes = $process.PrivateMemorySize64
            WorkingSetBytes = $process.WorkingSet64
            HandleCount = $process.HandleCount
            ThreadCount = $process.Threads.Count
            GdiCount = [AdaptivePerformanceNative]::GetGuiResources(
                $processHandle, 0)
        }
    }
    finally {
        [void][AdaptivePerformanceNative]::CloseHandle($processHandle)
    }
}

function Format-Delta(
    [string]$Name,
    [object]$Before,
    [object]$After
) {
    @(
        "[$Name]"
        "DurationSeconds=$(
            [Math]::Round(
                ($After.Time - $Before.Time).TotalSeconds, 3))"
        "CpuMilliseconds=$(
            [Math]::Round(
                $After.CpuMilliseconds - $Before.CpuMilliseconds, 3))"
        "PrivateBytesDelta=$(
            $After.PrivateBytes - $Before.PrivateBytes)"
        "WorkingSetBytesDelta=$(
            $After.WorkingSetBytes - $Before.WorkingSetBytes)"
        "HandleDelta=$(
            $After.HandleCount - $Before.HandleCount)"
        "ThreadDelta=$(
            $After.ThreadCount - $Before.ThreadCount)"
        "GdiDelta=$(
            [int]$After.GdiCount - [int]$Before.GdiCount)"
    )
}

function Get-LegacyLogSnapshot {
    $path = 'C:\tmp\adaptive-taskbar-morph-runtime.log'
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
        return [pscustomobject]@{
            Exists = $false
            Length = [int64]0
            LastWriteTimeUtc = $null
        }
    }
    $item = Get-Item -LiteralPath $path
    return [pscustomobject]@{
        Exists = $true
        Length = [int64]$item.Length
        LastWriteTimeUtc = $item.LastWriteTimeUtc
    }
}

$shell = New-Object -ComObject Shell.Application
try {
    $shell.MinimizeAll()
    Start-Sleep -Seconds 2

    $legacyLogBefore = Get-LegacyLogSnapshot
    $idleStart = Get-ExplorerSample
    Start-Sleep -Seconds $IdleSeconds
    $idleEnd = Get-ExplorerSample

    if (-not $SkipRapidSwitches) {
        $loadStart = Get-ExplorerSample
        $rapidProcess = Start-Process -FilePath 'powershell.exe' `
            -WindowStyle Hidden -PassThru -Wait `
            -ArgumentList @(
                '-NoProfile',
                '-ExecutionPolicy', 'Bypass',
                '-File', "`"$rapidSwitchScript`""
            )
        if ($rapidProcess.ExitCode -ne 0) {
            throw "Rapid switching exited with code $($rapidProcess.ExitCode)"
        }
        $loadEnd = Get-ExplorerSample

        Start-Sleep -Seconds $SettleSeconds
        $settled = Get-ExplorerSample
    } else {
        $loadStart = $idleEnd
        $loadEnd = $idleEnd
        $settled = $idleEnd
    }
}
finally {
    $shell.UndoMinimizeALL()
    [void][Runtime.InteropServices.Marshal]::FinalReleaseComObject($shell)
}

$gdiDelta = [int]$settled.GdiCount - [int]$idleEnd.GdiCount
$handleDelta = $settled.HandleCount - $idleEnd.HandleCount
$threadDelta = $settled.ThreadCount - $idleEnd.ThreadCount
$idleCpuMs = $idleEnd.CpuMilliseconds - $idleStart.CpuMilliseconds
$legacyLogAfter = Get-LegacyLogSnapshot
$customLogNotWritten =
    ($legacyLogBefore.Exists -eq $legacyLogAfter.Exists) -and
    ($legacyLogBefore.Length -eq $legacyLogAfter.Length) -and
    ($legacyLogBefore.LastWriteTimeUtc -eq $legacyLogAfter.LastWriteTimeUtc)
$traceStayedIdle = $customLogNotWritten -and ($idleCpuMs -le 500)

$lines = @(
    "ExplorerPid=$($idleStart.Pid)"
    "CustomLogNotWritten=$customLogNotWritten"
    "TraceStayedIdle=$traceStayedIdle"
) +
    (Format-Delta 'Idle capsules' $idleStart $idleEnd) +
    (Format-Delta 'Rapid switching' $loadStart $loadEnd) +
    (Format-Delta 'Post-load settle' $loadEnd $settled) +
    @(
        "SettledVsIdlePrivateBytes=$(
            $settled.PrivateBytes - $idleEnd.PrivateBytes)"
        "SettledVsIdleGdi=$gdiDelta"
        "SettledVsIdleHandles=$handleDelta"
        "SettledVsIdleThreads=$threadDelta"
    )

New-Item -ItemType Directory -Path (Split-Path -Parent $outputPath) `
    -Force | Out-Null
$lines | Set-Content -LiteralPath $outputPath -Encoding UTF8
$lines

if (-not $customLogNotWritten) {
    throw "Performance check failed: legacy runtime trace file was created or modified during the run."
}

if (-not $traceStayedIdle) {
    throw "Performance check failed: Explorer idle CPU exceeded threshold (${idleCpuMs}ms)."
}

if ([Math]::Abs($gdiDelta) -gt 25) {
    throw "Performance check failed: GDI leak detected ($gdiDelta delta)"
}

if ($handleDelta -gt 100) {
    throw "Performance check failed: Handle leak detected ($handleDelta delta)"
}

if ($threadDelta -gt 5) {
    throw "Performance check failed: Thread leak detected ($threadDelta delta)"
}

$perfData = [ordered]@{
    ExplorerPid = $idleStart.Pid
    TraceStayedIdle = $traceStayedIdle
    IdleDurationSec = [Math]::Round(($idleEnd.Time - $idleStart.Time).TotalSeconds, 2)
    IdleCpuMs = [Math]::Round($idleCpuMs, 2)
    SettledVsIdleGdi = $gdiDelta
    SettledVsIdleHandles = $handleDelta
    SettledVsIdleThreads = $threadDelta
    SettledVsIdlePrivateBytes = ($settled.PrivateBytes - $idleEnd.PrivateBytes)
    PerformanceGatesPassed = $true
}

$perfJson = $perfData | ConvertTo-Json -Depth 4
$perfJson | Set-Content -LiteralPath $jsonOutputPath -Encoding UTF8

if ($AsJson) {
    Write-Output $perfJson
}
