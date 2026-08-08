param(
    [string]$StylerSource =
        'C:\tmp\windhawk-mods-audit\mods\windows-11-taskbar-styler.wh.cpp'
)

$ErrorActionPreference = 'Stop'
if (-not (Test-Path -LiteralPath $StylerSource -PathType Leaf)) {
    throw "Taskbar Styler source is missing: $StylerSource"
}
$source = Get-Content -LiteralPath $StylerSource -Raw -Encoding UTF8
$required = @(
    '@version\s+1\.8',
    'mutationType\s*==\s*Add',
    'ApplyCustomizations\(element\.Handle, frameworkElement, element\.Type\)',
    'Property=>VarName',
    'RegisterPropertyChangedCallback',
    'Per-XamlRoot scope for the style variable registry',
    'element\.XamlRoot\(\)'
)
foreach ($pattern in $required) {
    if ($source -notmatch $pattern) {
        throw "Taskbar Styler seam requirement is missing: $pattern"
    }
}
Write-Output 'Taskbar Styler 1.8 dynamic-element, Tag-capture, and per-XamlRoot seam checks passed.'
