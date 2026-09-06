$ErrorActionPreference = 'Stop'

$workspace = Split-Path -Parent $PSScriptRoot
$tempRoot = Join-Path ([IO.Path]::GetTempPath()) (
    'adaptive-release-contract-' + [Guid]::NewGuid().ToString('N'))
$tempTools = Join-Path $tempRoot 'tools'
$outputDirectory = Join-Path $tempRoot 'evidence'

function Assert-Equal($Expected, $Actual, [string]$Message) {
    if ($Expected -ne $Actual) {
        throw "$Message (expected=$Expected actual=$Actual)"
    }
}

try {
    New-Item -ItemType Directory -Path $tempTools -Force | Out-Null
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'verify-adaptive-release.ps1') `
        -Destination (Join-Path $tempTools 'verify-adaptive-release.ps1')
    New-Item -ItemType Directory -Path (Join-Path $tempRoot 'tests') | Out-Null
    Set-Content -LiteralPath `
        (Join-Path $tempRoot 'tests\adaptive-taskbar-morph-logic-tests.cpp') `
        -Value '// contract fixture' -Encoding UTF8

    $passingStub = "exit 0`r`n"
    foreach ($name in @(
        'test-adaptive-logic.ps1',
        'check-powershell-syntax.ps1',
        'validate-public-mod.ps1',
        'verify-adaptive-pixels.ps1',
        'verify-adaptive-foreground.ps1',
        'test-adaptive-multimonitor.ps1',
        'test-adaptive-auto-hide.ps1',
        'verify-adaptive-restoration.ps1',
        'test-adaptive-performance.ps1'
    )) {
        Set-Content -LiteralPath (Join-Path $tempTools $name) `
            -Value $passingStub -Encoding UTF8
    }

    Set-Content -LiteralPath (Join-Path $tempTools 'build-adaptive.ps1') `
        -Encoding UTF8 -Value @'
$workspace = Split-Path -Parent $PSScriptRoot
[IO.File]::WriteAllBytes(
    (Join-Path $workspace '.adaptive-taskbar-morph-build-test.dll'),
    [byte[]](1, 2, 3, 4))
exit 0
'@

    Set-Content -LiteralPath (Join-Path $tempTools 'verify-adaptive-live.ps1') `
        -Encoding UTF8 -Value @'
param([string]$OutputPath)
$workspace = Split-Path -Parent $PSScriptRoot
$dll = Join-Path $workspace '.adaptive-taskbar-morph-build-test.dll'
$stream = [IO.File]::OpenRead($dll)
$sha = [Security.Cryptography.SHA256]::Create()
try {
    $hash = [BitConverter]::ToString($sha.ComputeHash($stream)).Replace('-', '')
}
finally {
    $sha.Dispose()
    $stream.Dispose()
}
@("Loaded=$dll", "SHA256=$hash", 'HashesMatch=True') |
    Set-Content -LiteralPath $OutputPath -Encoding UTF8
exit 0
'@

    & powershell -NoProfile -ExecutionPolicy Bypass `
        -File (Join-Path $tempTools 'verify-adaptive-release.ps1') `
        -OutputDirectory $outputDirectory -SkipPerformance | Out-Null
    if ($LASTEXITCODE -ne 0) {
        throw "Verifier exited with code $LASTEXITCODE"
    }

    $manifest = Get-Content -Raw `
        (Join-Path $outputDirectory 'verification-manifest.json') |
        ConvertFrom-Json
    Assert-Equal 'SKIPPED' `
        $manifest.Gates.'Gate 8 (Performance & Resource Stability)'.Status `
        'SkipPerformance must remain visible in gate evidence'
    Assert-Equal 'PARTIAL' $manifest.OverallStatus `
        'A skipped release gate must not produce an all-gates-passed result'
    $markdown = Get-Content -Raw `
        (Join-Path $outputDirectory 'verification-manifest.md')
    if ($markdown -notmatch [regex]::Escape('| Gate | Status | Duration |')) {
        throw 'Markdown gate table must declare the three columns it emits'
    }

    Set-Content -LiteralPath (Join-Path $tempTools 'validate-public-mod.ps1') `
        -Value "exit 7`r`n" -Encoding UTF8
    $failedOutput = Join-Path $tempRoot 'failed-evidence'
    & powershell -NoProfile -ExecutionPolicy Bypass `
        -File (Join-Path $tempTools 'verify-adaptive-release.ps1') `
        -OutputDirectory $failedOutput -SkipPerformance | Out-Null
    if ($LASTEXITCODE -eq 0) {
        throw 'A failed gate must return a non-zero process exit code'
    }
    $failedManifestPath = Join-Path $failedOutput 'verification-manifest.json'
    if (-not (Test-Path -LiteralPath $failedManifestPath)) {
        throw 'A failed run must still write an evidence manifest'
    }
    $failedManifest = Get-Content -Raw $failedManifestPath | ConvertFrom-Json
    Assert-Equal 'FAIL' `
        $failedManifest.Gates.'Gate 1 (Logic & Syntax Verification)'.Status `
        'The failing gate must remain visible in evidence'
    Assert-Equal 'FAILED' $failedManifest.OverallStatus `
        'A failed gate must produce a failed overall result'

    Set-Content -LiteralPath (Join-Path $tempTools 'validate-public-mod.ps1') `
        -Value $passingStub -Encoding UTF8
    Set-Content -LiteralPath (Join-Path $tempTools 'build-adaptive.ps1') `
        -Value "exit 5`r`n" -Encoding UTF8
    Set-Content -LiteralPath (Join-Path $tempTools 'verify-adaptive-live.ps1') `
        -Value "exit 6`r`n" -Encoding UTF8
    Remove-Item -LiteralPath `
        (Join-Path $tempRoot '.adaptive-taskbar-morph-build-test.dll') `
        -ErrorAction SilentlyContinue
    $hashFailureOutput = Join-Path $tempRoot 'hash-failure-evidence'
    & powershell -NoProfile -ExecutionPolicy Bypass `
        -File (Join-Path $tempTools 'verify-adaptive-release.ps1') `
        -OutputDirectory $hashFailureOutput -SkipPerformance | Out-Null
    if ($LASTEXITCODE -eq 0) {
        throw 'Failed build and live hash gates must return non-zero'
    }
    $hashFailureManifest = Get-Content -Raw `
        (Join-Path $hashFailureOutput 'verification-manifest.json') |
        ConvertFrom-Json
    Assert-Equal $false `
        $hashFailureManifest.Binaries.Sha256EqualityVerified `
        'Missing hashes must never be reported as equal'
    Assert-Equal 'NOT_VERIFIED' `
        $hashFailureManifest.VerificationMatrix.RestorationAndConflictMatrix.ProductionDllHashEquality `
        'Verification matrix must agree with binary equality evidence'

    Write-Output 'Release verifier public status contract passed'
}
finally {
    if (Test-Path -LiteralPath $tempRoot) {
        Remove-Item -LiteralPath $tempRoot -Recurse -Force
    }
}
