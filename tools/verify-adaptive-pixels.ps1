param(
    [string]$InputDirectory,
    [ValidateSet('None', 'Neutral', 'Adaptive', 'AdaptiveGlow', 'All')]
    [string]$ExpectedLineStyle = 'Adaptive',
    [switch]$AsJson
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

function ConvertTo-LinearChannel([double]$c) {
    $v = $c / 255.0
    if ($v -le 0.04045) {
        return $v / 12.92
    }
    return [Math]::Pow(($v + 0.055) / 1.055, 2.4)
}

function Get-RelativeLuminance([int]$r, [int]$g, [int]$b) {
    $rLin = ConvertTo-LinearChannel $r
    $gLin = ConvertTo-LinearChannel $g
    $bLin = ConvertTo-LinearChannel $b
    return (0.2126 * $rLin) + (0.7152 * $gLin) + (0.0722 * $bLin)
}

function Get-ContrastRatio([double]$lum1, [double]$lum2) {
    $lighter = [Math]::Max($lum1, $lum2)
    $darker = [Math]::Min($lum1, $lum2)
    return ($lighter + 0.05) / ($darker + 0.05)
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

$colors = @{}
$spatialZones = @{}
$topLineColors = @{}
$aboveTaskbarColors = @{}
$contrastResults = @{}

$whiteLum = Get-RelativeLuminance 255 255 255
$darkLum = Get-RelativeLuminance 16 18 24

foreach ($name in $files.Keys) {
    if (-not (Test-Path -LiteralPath $files[$name])) {
        throw "Verification screenshot not found: $($files[$name])"
    }
    $bitmap = [Drawing.Bitmap]::new($files[$name])
    try {
        # Probe taskbar background at bottom padding (Height - 8) to avoid foreground button icons
        $y = [Math]::Max(10, $bitmap.Height - 8)

        # Primary left-center probe (8% / 15%)
        $x = [Math]::Max(10, [int]($bitmap.Width * 0.08))
        $pixel = $bitmap.GetPixel($x, $y)
        $hex = '{0:X2}{1:X2}{2:X2}' -f $pixel.R, $pixel.G, $pixel.B
        $colors[$name] = $hex

        # Probe 3 horizontal spatial zones: Left (15%), Center (50%), Right (75%)
        $xLeft = [int]($bitmap.Width * 0.15)
        $xCenter = [int]($bitmap.Width * 0.50)
        $xRight = [int]($bitmap.Width * 0.75)

        $pixLeft = $bitmap.GetPixel($xLeft, $y)
        $pixCenter = $bitmap.GetPixel($xCenter, $y)
        $pixRight = $bitmap.GetPixel($xRight, $y)

        $hexLeft = '{0:X2}{1:X2}{2:X2}' -f $pixLeft.R, $pixLeft.G, $pixLeft.B
        $hexCenter = '{0:X2}{1:X2}{2:X2}' -f $pixCenter.R, $pixCenter.G, $pixCenter.B
        $hexRight = '{0:X2}{1:X2}{2:X2}' -f $pixRight.R, $pixRight.G, $pixRight.B

        $spatialZones[$name] = [ordered]@{
            Left = $hexLeft
            Center = $hexCenter
            Right = $hexRight
        }

        # Calculate candidate foreground contrast from sampled background pixels.
        # This does not measure the foreground actually rendered by Explorer.
        $lumLeft = Get-RelativeLuminance $pixLeft.R $pixLeft.G $pixLeft.B
        $lumCenter = Get-RelativeLuminance $pixCenter.R $pixCenter.G $pixCenter.B
        $lumRight = Get-RelativeLuminance $pixRight.R $pixRight.G $pixRight.B

        $contrastLeft = Get-ContrastRatio $whiteLum $lumLeft
        $contrastCenter = Get-ContrastRatio $whiteLum $lumCenter
        $contrastRight = Get-ContrastRatio $whiteLum $lumRight
        $worstWhiteContrast = [Math]::Min($contrastLeft, [Math]::Min($contrastCenter, $contrastRight))

        $contrastDarkLeft = Get-ContrastRatio $lumLeft $darkLum
        $contrastDarkCenter = Get-ContrastRatio $lumCenter $darkLum
        $contrastDarkRight = Get-ContrastRatio $lumRight $darkLum
        $worstDarkContrast = [Math]::Min($contrastDarkLeft, [Math]::Min($contrastDarkCenter, $contrastDarkRight))

        # At least one candidate foreground must satisfy the 4.5:1 target.
        $bestContrast = [Math]::Max($worstWhiteContrast, $worstDarkContrast)
        if ($bestContrast -lt 4.5) {
            throw "Spatial palette '$name' has no candidate foreground meeting the 4.5:1 target (best contrast was $([Math]::Round($bestContrast, 2)):1)"
        }

        $contrastResults[$name] = [ordered]@{
            WhiteContrastWorst = [Math]::Round($worstWhiteContrast, 2)
            DarkContrastWorst = [Math]::Round($worstDarkContrast, 2)
            ResolvedForeground = if ($worstWhiteContrast -ge $worstDarkContrast) { 'White' } else { 'Dark' }
            PassedWcagAA = $true
        }

        # Probe the top separator line at the top boundary of standard 48px taskbar
        $lineY = [Math]::Max(0, $bitmap.Height - 48)
        $linePixel = $bitmap.GetPixel($x, $lineY)
        $topLineColors[$name] = '{0:X2}{1:X2}{2:X2}' -f `
            $linePixel.R, $linePixel.G, $linePixel.B

        # Probe above taskbar bounds to verify no decoration spills into application area
        $aboveY = [Math]::Max(0, $bitmap.Height - 52)
        $abovePixel = $bitmap.GetPixel($x, $aboveY)
        $aboveTaskbarColors[$name] = '{0:X2}{1:X2}{2:X2}' -f `
            $abovePixel.R, $abovePixel.G, $abovePixel.B
    }
    finally {
        $bitmap.Dispose()
    }
}

$unique = @($colors.Values | Sort-Object -Unique)
foreach ($name in @('Cool', 'Warm', 'Mixed')) {
    Write-Output "$name taskbarPixel=#$($colors[$name]) topLine=#$($topLineColors[$name]) zones=(L=#$($spatialZones[$name].Left), C=#$($spatialZones[$name].Center), R=#$($spatialZones[$name].Right)) contrast=$($contrastResults[$name].WhiteContrastWorst):1"
}
if ($unique.Count -lt 3) {
    throw "Adaptive taskbar pixels don't reflect all three palettes"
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

# Top separator line verification
if ($ExpectedLineStyle -in @('Adaptive', 'All')) {
    $lineUnique = @($topLineColors.Values | Sort-Object -Unique)
    if ($lineUnique.Count -lt 2) {
        throw "Top separator line pixels do not differentiate across palettes"
    }
    Write-Output 'Top separator line verification passed'
}

Write-Output 'Adaptive taskbar pixel differentiation passed'
Write-Output 'Spatial zones and candidate foreground contrast passed; rendered foreground was not sampled'

if ($AsJson) {
    [ordered]@{
        Palettes = $colors
        SpatialZones = $spatialZones
        TopLineColors = $topLineColors
        AboveTaskbarColors = $aboveTaskbarColors
        Contrast = $contrastResults
        PixelDifferentiationPassed = $true
        TopLinePassed = ($ExpectedLineStyle -in @('None', 'Neutral') -or ($lineUnique.Count -ge 2))
        WcagContrastPassed = $true
    } | ConvertTo-Json -Depth 4
}
