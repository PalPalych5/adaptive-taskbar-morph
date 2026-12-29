$ErrorActionPreference = 'Stop'

$scripts = @(
    'build-adaptive.ps1',
    'test-adaptive-logic.ps1',
    'install-adaptive-local.ps1',
    'verify-adaptive-live.ps1',
    'validate-public-mod.ps1',
    'capture-adaptive-scenes.ps1',
    'capture-adaptive-modes.ps1',
    'capture-adaptive-transition.ps1',
    'capture-adaptive-showcase.ps1',
    'showcase-capture-support.ps1',
    'showcase-frame-worker.ps1',
    'showcase-clean-environment.ps1',
    'test-showcase-pipeline.ps1',
    'build-release-assets.ps1',
    'test-adaptive-performance.ps1',
    'verify-adaptive-pixels.ps1',
    'verify-showcase-motion.ps1',
    'always-preset-capture-support.ps1',
    'test-always-preset-captures.ps1',
    'verify-always-preset-captures.ps1',
    'capture-always-preset-scenes.ps1',
    'test-always-preset-fault-restoration.ps1',
    'test-reproducible-build.ps1',
    'test-adaptive-property-restoration.ps1',
    'test-adaptive-capture-sources.ps1',
    'verify-adaptive-foreground.ps1',
    'verify-adaptive-conflicts.ps1',
    'test-adaptive-multimonitor.ps1',
    'test-adaptive-auto-hide.ps1',
    'verify-adaptive-restoration.ps1',
    'verify-adaptive-release.ps1',
    'verify-adaptive-release-contract-tests.ps1',
    'test-showcase-site.ps1'
)

$allErrors = [Collections.Generic.List[object]]::new()
foreach ($script in $scripts) {
    $path = Join-Path $PSScriptRoot $script
    $tokens = $null
    $errors = $null
    [void][Management.Automation.Language.Parser]::ParseFile(
        $path, [ref]$tokens, [ref]$errors)
    foreach ($parseError in $errors) {
        $allErrors.Add($parseError)
    }
}

if ($allErrors.Count -gt 0) {
    $allErrors | Format-List
    throw "PowerShell parse failed with $($allErrors.Count) error(s)"
}

Write-Output "PowerShell parse passed for $($scripts.Count) scripts"
