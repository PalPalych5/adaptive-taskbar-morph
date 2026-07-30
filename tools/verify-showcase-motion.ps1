param(
    [string]$InputDirectory
)

$ErrorActionPreference = 'Stop'

Add-Type -AssemblyName System.Drawing

$workspace = Split-Path -Parent $PSScriptRoot
if (-not $InputDirectory) {
    $InputDirectory =
        Join-Path $workspace '.local\captures\showcase-transition'
}

$frames = @(
    Get-ChildItem -LiteralPath $InputDirectory -Filter 'frame-*.bmp' |
        Sort-Object Name
)
if ($frames.Count -ne 270) {
    throw "Expected 270 showcase frames, found $($frames.Count)"
}
for ($index = 1; $index -le $frames.Count; $index++) {
    $expectedName = 'frame-{0:D3}.bmp' -f $index
    if ($frames[$index - 1].Name -ne $expectedName) {
        throw (
            "Showcase frame sequence is incomplete at $expectedName; " +
            "found $($frames[$index - 1].Name)"
        )
    }
}

function Get-ShowcaseFramePixel(
    [int]$Frame,
    [double]$XRatio,
    [int]$BottomOffset
) {
    $path = Join-Path $InputDirectory ('frame-{0:D3}.bmp' -f $Frame)
    $bitmap = [Drawing.Bitmap]::new($path)
    try {
        $x = [Math]::Min(
            $bitmap.Width - 1,
            [Math]::Max(0, [int]($bitmap.Width * $XRatio)))
        $y = [Math]::Min(
            $bitmap.Height - 1,
            [Math]::Max(0, $bitmap.Height - $BottomOffset))
        return $bitmap.GetPixel($x, $y)
    }
    finally {
        $bitmap.Dispose()
    }
}

function Get-ShowcaseColorDistance(
    [Drawing.Color]$First,
    [Drawing.Color]$Second
) {
    return [Math]::Sqrt(
        [Math]::Pow($First.R - $Second.R, 2) +
        [Math]::Pow($First.G - $Second.G, 2) +
        [Math]::Pow($First.B - $Second.B, 2))
}

$coolReference = Get-ShowcaseFramePixel `
    -Frame 120 -XRatio 0.5 -BottomOffset 230
foreach ($frame in 67..92) {
    $pixel = Get-ShowcaseFramePixel `
        -Frame $frame -XRatio 0.5 -BottomOffset 230
    $distance = Get-ShowcaseColorDistance $pixel $coolReference
    if ($distance -gt 18) {
        throw (
            "Window morph lost continuous source coverage at frame $frame; " +
            "colorDistance=$([Math]::Round($distance, 1))"
        )
    }
}

$overlayReference = Get-ShowcaseFramePixel `
    -Frame 120 -XRatio 0.08 -BottomOffset 230
foreach ($frame in 67..84) {
    $pixel = Get-ShowcaseFramePixel `
        -Frame $frame -XRatio 0.08 -BottomOffset 30
    $distance =
        Get-ShowcaseColorDistance $pixel $overlayReference
    if ($distance -lt 15) {
        throw (
            "Morph overlay covered the taskbar at frame $frame; " +
            "colorDistance=$([Math]::Round($distance, 1))"
        )
    }
}

$mixedSourceReference = Get-ShowcaseFramePixel `
    -Frame 270 -XRatio 0.5 -BottomOffset 230
foreach ($frame in @(197, 220, 245, 270)) {
    $pixel = Get-ShowcaseFramePixel `
        -Frame $frame -XRatio 0.5 -BottomOffset 230
    $distance =
        Get-ShowcaseColorDistance $pixel $mixedSourceReference
    if ($distance -gt 8) {
        throw (
            "Mixed source is not stable during the final hold at frame " +
            "$frame; colorDistance=$([Math]::Round($distance, 1))"
        )
    }
}

$mixedTaskbarReference = Get-ShowcaseFramePixel `
    -Frame 270 -XRatio 0.08 -BottomOffset 30
foreach ($frame in @(197, 220, 245, 270)) {
    $pixel = Get-ShowcaseFramePixel `
        -Frame $frame -XRatio 0.08 -BottomOffset 30
    $distance =
        Get-ShowcaseColorDistance $pixel $mixedTaskbarReference
    if ($distance -gt 10) {
        throw (
            "Adaptive taskbar is not stable during the final Mixed hold at " +
            "frame $frame; colorDistance=$([Math]::Round($distance, 1))"
        )
    }
}

Write-Output (
    'showcase motion passed: continuous native morph and 75-frame ' +
    'Mixed hold')
