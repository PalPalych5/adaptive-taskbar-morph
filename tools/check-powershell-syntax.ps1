$ErrorActionPreference = 'Stop'

$scripts = Get-ChildItem -Path $PSScriptRoot -Filter '*.ps1' -File |
    Sort-Object Name

$allErrors = [Collections.Generic.List[object]]::new()
foreach ($script in $scripts) {
    $tokens = $null
    $errors = $null
    [void][Management.Automation.Language.Parser]::ParseFile(
        $script.FullName, [ref]$tokens, [ref]$errors)
    foreach ($parseError in $errors) {
        $allErrors.Add($parseError)
    }
}

if ($allErrors.Count -gt 0) {
    $allErrors | Format-List
    throw "PowerShell parse failed with $($allErrors.Count) error(s)"
}

Write-Output "PowerShell parse passed for $($scripts.Count) scripts"
