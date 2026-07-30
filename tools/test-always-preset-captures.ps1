$ErrorActionPreference = 'Stop'

$supportPath =
    Join-Path $PSScriptRoot 'always-preset-capture-support.ps1'
if (-not (Test-Path -LiteralPath $supportPath -PathType Leaf)) {
    throw "Always preset capture support is missing: $supportPath"
}
. $supportPath

function Assert-Equal($Actual, $Expected, [string]$Message) {
    if ($Actual -ne $Expected) {
        throw "$Message. Expected '$Expected', got '$Actual'"
    }
}

function Assert-True([bool]$Condition, [string]$Message) {
    if (-not $Condition) {
        throw $Message
    }
}

$workspace = Split-Path -Parent $PSScriptRoot
$matrix = @(Get-AlwaysPresetCaptureMatrix -Workspace $workspace)

Assert-Equal $matrix.Count 2 `
    'Always capture matrix must define two presets'
Assert-Equal $matrix[0].Slug 'always-capsules' `
    'First matrix entry must describe Always Capsules'
Assert-Equal $matrix[0].Mode 'capsules' `
    'Always Capsules must use the Capsules override'
Assert-Equal $matrix[0].ModeId 0 `
    'Always Capsules must produce runtime mode 0'
Assert-Equal $matrix[1].Slug 'always-full-bar' `
    'Second matrix entry must describe Always Full bar'
Assert-Equal $matrix[1].Mode 'fullBar' `
    'Always Full bar must use the Full bar override'
Assert-Equal $matrix[1].ModeId 1 `
    'Always Full bar must produce runtime mode 1'

$allCaptures = @(
    foreach ($preset in $matrix) {
        Assert-Equal $preset.Scenes.Count 3 `
            "$($preset.Slug) must define three scenes"
        Assert-Equal ($preset.Scenes.Name -join ',') `
            'desktop,windowed,maximized' `
            "$($preset.Slug) scene order is invalid"
        $preset.Scenes.Path
    }
)
Assert-Equal $allCaptures.Count 6 `
    'Always capture matrix must expose six captures'
Assert-Equal @($allCaptures | Select-Object -Unique).Count 6 `
    'Every Always scene must use a unique capture path'
Assert-True (
    @($allCaptures | Where-Object {
        -not $_.StartsWith(
            (Join-Path $workspace '.local\captures\presets'),
            [StringComparison]::OrdinalIgnoreCase)
    }).Count -eq 0
) 'Always captures must stay in the private preset capture directory'

Write-Output 'always preset capture matrix tests passed'
