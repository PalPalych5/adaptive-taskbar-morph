param(
    [string]$InputDirectory
)

$ErrorActionPreference = 'Stop'

Add-Type -AssemblyName System.Drawing

$workspace = Split-Path -Parent $PSScriptRoot
if (-not $InputDirectory) {
    $InputDirectory = Join-Path $workspace 'assets\screenshots'
}
$files = @{
    Cool = Join-Path $InputDirectory 'cool.png'
    Warm = Join-Path $InputDirectory 'warm.png'
    Mixed = Join-Path $InputDirectory 'mixed.png'
}
if ((Split-Path -Leaf $InputDirectory) -eq 'screenshots') {
    $files = @{
        Cool = Join-Path $InputDirectory 'adaptive-cool.png'
        Warm = Join-Path $InputDirectory 'adaptive-warm.png'
        Mixed = Join-Path $InputDirectory 'adaptive-mixed.png'
    }
}

$colors = @{}
foreach ($name in $files.Keys) {
    $bitmap = [Drawing.Bitmap]::new($files[$name])
    try {
        $x = [Math]::Max(10, [int]($bitmap.Width * 0.08))
        $y = [Math]::Max(10, $bitmap.Height - 30)
        $pixel = $bitmap.GetPixel($x, $y)
        $colors[$name] = '{0:X2}{1:X2}{2:X2}' -f `
            $pixel.R, $pixel.G, $pixel.B
    }
    finally {
        $bitmap.Dispose()
    }
}

$unique = @($colors.Values | Sort-Object -Unique)
foreach ($name in @('Cool', 'Warm', 'Mixed')) {
    Write-Output "$name taskbarPixel=#$($colors[$name])"
}
if ($unique.Count -lt 3) {
    throw "Adaptive taskbar pixels don't reflect all three palettes"
}

function Get-RgbDistance([string]$First, [string]$Second) {
    $firstRgb = 0, 2, 4 | ForEach-Object {
        [Convert]::ToInt32($First.Substring($_, 2), 16)
    }
    $secondRgb = 0, 2, 4 | ForEach-Object {
        [Convert]::ToInt32($Second.Substring($_, 2), 16)
    }
    return [Math]::Sqrt(
        [Math]::Pow($firstRgb[0] - $secondRgb[0], 2) +
        [Math]::Pow($firstRgb[1] - $secondRgb[1], 2) +
        [Math]::Pow($firstRgb[2] - $secondRgb[2], 2))
}

foreach ($pair in @(
        @('Cool', 'Warm'),
        @('Cool', 'Mixed'),
        @('Warm', 'Mixed')
    )) {
    $distance = Get-RgbDistance `
        -First $colors[$pair[0]] `
        -Second $colors[$pair[1]]
    if ($distance -lt 18) {
        throw "Adaptive taskbar pixels are too similar: " +
            "$($pair[0])/$($pair[1]) distance=$distance"
    }
}

Write-Output 'Adaptive taskbar pixel differentiation passed'
