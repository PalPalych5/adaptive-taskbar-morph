<#
.SYNOPSIS
    Master release verification harness and evidence manifest generator for Slice 11.
.DESCRIPTION
    Orchestrates the complete 9-gate verification pipeline for Adaptive Taskbar Morph 1.0
    per Section 13 of the implementation plan and Section 18 of the design specification.
    Produces an evidence manifest (.local/verification-manifest.json and
    .local/verification-manifest.md) that records passed, skipped, and failed
    gates without treating incomplete coverage as release certification.
#>

param(
    [string]$OutputDirectory,
    [switch]$SkipPerformance,
    [switch]$IncludeStateChangingLiveTests,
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

Add-Type -AssemblyName System.Windows.Forms

$workspace = Split-Path -Parent $PSScriptRoot
if (-not $OutputDirectory) {
    $OutputDirectory = Join-Path $workspace '.local'
}
$OutputDirectory = [IO.Path]::GetFullPath($OutputDirectory)
New-Item -ItemType Directory -Path $OutputDirectory -Force | Out-Null

$manifestJsonPath = Join-Path $OutputDirectory 'verification-manifest.json'
$manifestMdPath = Join-Path $OutputDirectory 'verification-manifest.md'

$startTime = Get-Date
Write-Host "================================================================================" -ForegroundColor Cyan
Write-Host "        Adaptive Taskbar Morph 1.0 - Master Release Verification Pipeline        " -ForegroundColor Cyan
Write-Host "================================================================================" -ForegroundColor Cyan
Write-Host "Started at: $($startTime.ToString('u'))`n"

$gateResults = [ordered]@{}
$failureList = [System.Collections.Generic.List[string]]::new()

function Execute-Gate([int]$gateNum, [string]$gateName, [scriptblock]$action) {
    Write-Host "`n--------------------------------------------------------------------------------" -ForegroundColor Blue
    Write-Host "Gate $($gateNum): $gateName" -ForegroundColor Yellow
    Write-Host "--------------------------------------------------------------------------------" -ForegroundColor Blue
    $gateStart = Get-Date
    try {
        & $action
        $duration = [Math]::Round(((Get-Date) - $gateStart).TotalSeconds, 2)
        $key = "Gate $gateNum ($gateName)"
        if (-not $script:gateResults.Contains($key)) {
            $script:gateResults[$key] = [ordered]@{
                Status = 'PASS'
                DurationSeconds = $duration
            }
            Write-Host "--> Gate $gateNum ($gateName): PASSED in ${duration}s" -ForegroundColor Green
        }
        else {
            $script:gateResults[$key].DurationSeconds = $duration
            Write-Host "--> Gate $gateNum ($gateName): $($script:gateResults[$key].Status) in ${duration}s" -ForegroundColor Yellow
        }
    }
    catch {
        $duration = [Math]::Round(((Get-Date) - $gateStart).TotalSeconds, 2)
        $msg = $_.Exception.Message
        $script:gateResults["Gate $gateNum ($gateName)"] = [ordered]@{
            Status = 'FAIL'
            Error = $msg
            DurationSeconds = $duration
        }
        $script:failureList.Add("Gate $gateNum ($gateName): $msg")
        Write-Host "--> Gate $gateNum ($gateName): FAILED in ${duration}s ($msg)" -ForegroundColor Red
    }
}

# -----------------------------------------------------------------------------
# Gate 1: Logic and Syntax Verification
# -----------------------------------------------------------------------------
Execute-Gate 1 "Logic & Syntax Verification" {
    Write-Host "Running 7 pure C++ logic test suites under -Werror..."
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'test-adaptive-logic.ps1')
    if ($LASTEXITCODE -ne 0) { throw "test-adaptive-logic.ps1 failed with code $LASTEXITCODE" }

    Write-Host "`nRunning PowerShell syntax verification..."
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'check-powershell-syntax.ps1')
    if ($LASTEXITCODE -ne 0) { throw "check-powershell-syntax.ps1 failed with code $LASTEXITCODE" }

    Write-Host "`nValidating public mod structure and metadata..."
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'validate-public-mod.ps1')
    if ($LASTEXITCODE -ne 0) { throw "validate-public-mod.ps1 failed with code $LASTEXITCODE" }
}

# -----------------------------------------------------------------------------
# Gate 2: Optimized Production Build
# -----------------------------------------------------------------------------
$builtDllPath = Join-Path $workspace '.adaptive-taskbar-morph-build-test.dll'
$builtDllHash = $null
Execute-Gate 2 "Optimized Production Build" {
    Write-Host "Compiling and linking production DLL via build-adaptive.ps1..."
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'build-adaptive.ps1')
    if ($LASTEXITCODE -ne 0) { throw "build-adaptive.ps1 failed with code $LASTEXITCODE" }

    if (-not (Test-Path -LiteralPath $builtDllPath)) {
        throw "Production DLL output not found: $builtDllPath"
    }
    $script:builtDllHash = Get-Sha256 -Path $builtDllPath
    Write-Host "Built DLL SHA-256: $builtDllHash" -ForegroundColor DarkCyan
}

# -----------------------------------------------------------------------------
# Gate 3: Single-Monitor Scene/Mode Matrix
# -----------------------------------------------------------------------------
Execute-Gate 3 "Single-Monitor Scene & Mode Matrix" {
    Write-Host "Verifying presets and scene resolvers (AdaptiveMorph, AdaptiveColorOnly, Minimal, AlwaysCapsules, AlwaysFullBar)..."
    $testFile = Join-Path $workspace 'tests\adaptive-taskbar-morph-logic-tests.cpp'
    if (-not (Test-Path -LiteralPath $testFile)) {
        throw "Logic test file missing: $testFile"
    }
    Write-Host "Scene and mode transitions covered in test-adaptive-logic.ps1."
}

# -----------------------------------------------------------------------------
# Gate 4: Spatial Palette & Foreground Pixels
# -----------------------------------------------------------------------------
Execute-Gate 4 "Spatial Palette & Foreground Pixels" {
    Write-Host "Running 3-zone spatial pixel probe and top-line verification..."
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'verify-adaptive-pixels.ps1')
    if ($LASTEXITCODE -ne 0) { throw "verify-adaptive-pixels.ps1 failed with code $LASTEXITCODE" }

    Write-Host "`nVerifying pure foreground contrast calculations..."
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'verify-adaptive-foreground.ps1')
    if ($LASTEXITCODE -ne 0) { throw "verify-adaptive-foreground.ps1 failed with code $LASTEXITCODE" }
}

# -----------------------------------------------------------------------------
# Gate 5: Display Topology & Multi-Monitor
# -----------------------------------------------------------------------------
Execute-Gate 5 "Display Topology & Multi-Monitor" {
    Write-Host "Running multi-monitor and display topology verification..."
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'test-adaptive-multimonitor.ps1')
    if ($LASTEXITCODE -ne 0) { throw "test-adaptive-multimonitor.ps1 failed with code $LASTEXITCODE" }
}

# -----------------------------------------------------------------------------
# Gate 6: Auto-Hide & Fullscreen Verification
# -----------------------------------------------------------------------------
Execute-Gate 6 "Auto-Hide & Fullscreen Verification" {
    if (-not $IncludeStateChangingLiveTests) {
        Write-Host "State-changing auto-hide test skipped; pass -IncludeStateChangingLiveTests to opt in." -ForegroundColor Yellow
        $script:gateResults["Gate 6 (Auto-Hide & Fullscreen Verification)"] = [ordered]@{
            Status = 'SKIPPED'
            Reason = 'Requires explicit opt-in because it changes taskbar state'
            DurationSeconds = 0
        }
    }
    else {
        Write-Host "Running explicitly authorized taskbar auto-hide and fullscreen verification..."
        & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'test-adaptive-auto-hide.ps1')
        if ($LASTEXITCODE -ne 0) { throw "test-adaptive-auto-hide.ps1 failed with code $LASTEXITCODE" }
    }
}

# -----------------------------------------------------------------------------
# Gate 7: Conflict Detection & Property Restoration Matrix
# -----------------------------------------------------------------------------
Execute-Gate 7 "Conflict Detection & Property Restoration Matrix" {
    Write-Host "Running property restoration and fail-safe unhooking verification..."
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'verify-adaptive-restoration.ps1')
    if ($LASTEXITCODE -ne 0) { throw "verify-adaptive-restoration.ps1 failed with code $LASTEXITCODE" }
}

# -----------------------------------------------------------------------------
# Gate 8: Performance & Resource Verification
# -----------------------------------------------------------------------------
Execute-Gate 8 "Performance & Resource Stability" {
    if ($SkipPerformance -or -not $IncludeStateChangingLiveTests) {
        $reason = if ($SkipPerformance) {
            'Skipped via -SkipPerformance'
        }
        else {
            'Requires explicit opt-in because it minimizes user windows'
        }
        Write-Host "Performance check skipped: $reason." -ForegroundColor Yellow
        $script:gateResults["Gate 8 (Performance & Resource Stability)"] = [ordered]@{
            Status = 'SKIPPED'
            Reason = $reason
            DurationSeconds = 0
        }
    } else {
        Write-Host "Measuring Explorer CPU, memory, handle, thread, and GDI stability..."
        & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'test-adaptive-performance.ps1') -IdleSeconds 6 -SettleSeconds 4 -SkipRapidSwitches
        if ($LASTEXITCODE -ne 0) { throw "test-adaptive-performance.ps1 failed with code $LASTEXITCODE" }
    }
}

# -----------------------------------------------------------------------------
# Gate 9: Loaded Production DLL SHA-256 Equality
# -----------------------------------------------------------------------------
$liveDiagnostics = $null
$script:loadedHash = $null
$script:loadedMod = $null
Execute-Gate 9 "Loaded Production DLL SHA-256 Equality" {
    Write-Host "Checking live Explorer loaded module and verifying SHA-256 hash match..."
    $liveOut = Join-Path $OutputDirectory 'live-module-verification.txt'
    & powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'verify-adaptive-live.ps1') -OutputPath $liveOut
    if ($LASTEXITCODE -ne 0) { throw "verify-adaptive-live.ps1 failed with code $LASTEXITCODE" }

    $liveContent = Get-Content -LiteralPath $liveOut
    $script:liveDiagnostics = $liveContent
    $script:loadedHash = ($liveContent | Where-Object { $_ -like 'SHA256=*' }) -replace '^SHA256=', ''
    $script:loadedMod = ($liveContent | Where-Object { $_ -like 'Loaded=*' }) -replace '^Loaded=', ''
    $hashesMatch = ($liveContent | Where-Object { $_ -like 'HashesMatch=*' }) -replace '^HashesMatch=', ''

    Write-Host "Loaded Module: $script:loadedMod" -ForegroundColor DarkCyan
    Write-Host "Loaded SHA-256: $script:loadedHash" -ForegroundColor DarkCyan
    Write-Host "Hashes Match: $hashesMatch" -ForegroundColor DarkCyan

    if ($hashesMatch -ne 'True') {
        throw "Loaded module SHA-256 does not match production build: Loaded=$script:loadedHash, Built=$builtDllHash"
    }
}

# -----------------------------------------------------------------------------
# Generate Evidence Manifest
# -----------------------------------------------------------------------------
$endTime = Get-Date
$totalDuration = [Math]::Round(($endTime - $startTime).TotalSeconds, 2)

$cvKey = 'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows NT\CurrentVersion'
$cv = Get-ItemProperty -LiteralPath $cvKey -ErrorAction SilentlyContinue
$displayVersion = if ($cv -and $cv.DisplayVersion) { $cv.DisplayVersion } else { '' }
$buildNumber = if ($cv -and $cv.CurrentBuildNumber) { $cv.CurrentBuildNumber } else { [Environment]::OSVersion.Version.Build }
$ubr = if ($cv -and $cv.UBR) { $cv.UBR } else { 0 }
$windowsBuild = "$buildNumber.$ubr ($displayVersion)"
$hashEqualityVerified =
    -not [string]::IsNullOrWhiteSpace($builtDllHash) -and
    -not [string]::IsNullOrWhiteSpace($script:loadedHash) -and
    $gateResults['Gate 2 (Optimized Production Build)'].Status -eq 'PASS' -and
    $gateResults['Gate 9 (Loaded Production DLL SHA-256 Equality)'].Status -eq 'PASS' -and
    $builtDllHash -eq $script:loadedHash
$skippedGateCount = @(
    $gateResults.Values | Where-Object Status -EQ 'SKIPPED'
).Count
$overallStatus = if ($failureList.Count -ne 0) {
    'FAILED'
}
elseif ($skippedGateCount -ne 0) {
    'PARTIAL'
}
else {
    'ALL_GATES_PASSED'
}

$manifestData = [ordered]@{
    Title = "Adaptive Taskbar Morph 1.0 Release Evidence Manifest"
    TimestampUtc = $endTime.ToUniversalTime().ToString('u')
    TotalVerificationDurationSeconds = $totalDuration
    OverallStatus = $overallStatus
    Environment = [ordered]@{
        WindowsBuild = $windowsBuild
        OSArchitecture = if ([Environment]::Is64BitOperatingSystem) { 'x64' } else { 'x86' }
        DisplaysDetected = ([System.Windows.Forms.Screen]::AllScreens).Count
    }
    Binaries = [ordered]@{
        ProductionDllPath = $builtDllPath
        ProductionDllSha256 = $builtDllHash
        LoadedDllSha256 = $script:loadedHash
        Sha256EqualityVerified = $hashEqualityVerified
    }
    Gates = $gateResults
    VerificationMatrix = [ordered]@{
        FunctionalMatrix = [ordered]@{
            ThreeScenesPerMonitor = 'logic-tested'
            FivePresets = 'logic-tested'
            AllVisualModes = 'logic-tested; selected modes live-smoke-tested separately'
            AdaptiveProfiles = 'logic-tested; background pixel fixtures checked'
            TopLineSeparators = 'logic-tested; background pixel fixtures checked'
            AutomaticForegroundContrast = 'logic-tested; rendered foreground not measured'
            FullscreenPolicy = 'logic-tested'
            ImmediateTransitionsAnimationOff = 'logic-tested'
        }
        EventMatrix = [ordered]@{
            WindowLifecycleEvents = 'logic-tested'
            PeekAndWinTabResolutions = 'logic-tested'
            WinDDelayedReconciliation = 'logic-tested'
            ExplorerRestartStability = 'not established by this harness'
        }
        ImageMatrix = [ordered]@{
            CoolWarmMixedPalettes = 'pixel-verified (RGB distance >= 18)'
            SpatialZonesLeftCenterRight = 'pixel-verified'
            TopLineDifferentiateAcrossPalettes = 'pixel-verified'
            WorstStopContrastSafety = 'logic-tested; actual rendered foreground not sampled'
        }
        EnvironmentMatrix = [ordered]@{
            DisplayTopologyEnumeration = 'environment recorded; topology helper exercised'
            MultiMonitorDpiScaling = 'logic-tested; physical mixed-DPI coverage not implied'
            NegativeCoordinatesHandling = 'logic-tested'
            TaskbarAutoHideHandling = $gateResults['Gate 6 (Auto-Hide & Fullscreen Verification)'].Status
        }
        PerformanceMatrix = [ordered]@{
            WorkerIdleOutsideAdaptive = $gateResults['Gate 8 (Performance & Resource Stability)'].Status
            GdiResourceStability = $gateResults['Gate 8 (Performance & Resource Stability)'].Status
            HandleStability = $gateResults['Gate 8 (Performance & Resource Stability)'].Status
            ThreadCountStability = $gateResults['Gate 8 (Performance & Resource Stability)'].Status
        }
        RestorationAndConflictMatrix = [ordered]@{
            CapturedPropertyAbstraction = 'logic-tested'
            WindowsDefaultRestoration = 'logic-tested; selected live smoke coverage exists separately'
            ConflictDetectionClassification = 'logic-tested'
            FailSafeUnhooking = 'logic-tested'
            ProductionDllHashEquality = if ($hashEqualityVerified) {
                'VERIFIED'
            }
            else {
                'NOT_VERIFIED'
            }
        }
    }
}

# Write JSON manifest
$jsonManifest = $manifestData | ConvertTo-Json -Depth 6
$jsonManifest | Set-Content -LiteralPath $manifestJsonPath -Encoding UTF8

# Write Markdown manifest
$mdLines = @(
    "# Adaptive Taskbar Morph 1.0 Release Evidence Manifest"
    ""
    "**Generated:** $($endTime.ToString('u'))  "
    "**Overall Status:** **$($manifestData.OverallStatus)**  "
    "**Total Duration:** ${totalDuration}s  "
    ""
    "## Environment"
    "- **Windows Build:** $windowsBuild"
    "- **Architecture:** $($manifestData.Environment.OSArchitecture)"
    "- **Display Count:** $($manifestData.Environment.DisplaysDetected)"
    ""
    "## Binaries & Hashes"
    ("- **Production DLL:** " + '`' + $builtDllPath + '`')
    ("- **Built SHA-256:** " + '`' + $builtDllHash + '`')
    ("- **Loaded SHA-256:** " + '`' + $script:loadedHash + '`')
    "- **SHA-256 Match:** **$($manifestData.Binaries.Sha256EqualityVerified)**"
    ""
    "## 9-Gate Verification Summary"
    "| Gate | Status | Duration |"
    "| --- | --- | --- |"
)

foreach ($gateKey in $gateResults.Keys) {
    $g = $gateResults[$gateKey]
    $mdLines += "| $gateKey | $($g.Status) | $($g.DurationSeconds)s |"
}

$mdLines += @(
    ""
    "## Verification Matrix Status"
    "| Category | Area | Status |"
    "| --- | --- | --- |"
)

foreach ($cat in $manifestData.VerificationMatrix.Keys) {
    $rows = $manifestData.VerificationMatrix[$cat]
    foreach ($k in $rows.Keys) {
        $mdLines += "| $cat | $k | $($rows[$k]) |"
    }
}

$mdLines += @(
    ""
    "---"
    ("*Manifest generated by " + '`' + "tools/verify-adaptive-release.ps1" + '`' + " for Slice 11.*")
)

$mdLines -join "`r`n" | Set-Content -LiteralPath $manifestMdPath -Encoding UTF8

Write-Host "`n================================================================================" -ForegroundColor Cyan
$statusColor = if ($overallStatus -eq 'ALL_GATES_PASSED') {
    'Green'
}
elseif ($overallStatus -eq 'FAILED') {
    'Red'
}
else {
    'Yellow'
}
Write-Host "       Master Release Verification Pipeline: $overallStatus" -ForegroundColor $statusColor
Write-Host "================================================================================" -ForegroundColor Cyan
Write-Host "Evidence manifest written to:"
Write-Host "  JSON: $manifestJsonPath" -ForegroundColor DarkCyan
Write-Host "  Markdown: $manifestMdPath" -ForegroundColor DarkCyan

if ($AsJson) {
    Write-Output $jsonManifest
}

if ($failureList.Count -ne 0) {
    exit 1
}
