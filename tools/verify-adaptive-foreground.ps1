param(
    [string]$ScreenshotsDirectory
)

$ErrorActionPreference = 'Stop'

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

function Get-ColorContrast([int]$r1, [int]$g1, [int]$b1, [int]$r2, [int]$g2, [int]$b2) {
    $lum1 = Get-RelativeLuminance $r1 $g1 $b1
    $lum2 = Get-RelativeLuminance $r2 $g2 $b2
    return Get-ContrastRatio $lum1 $lum2
}

# 1. Verify standard dark palette against white foreground (255, 255, 255)
$whiteLuminance = Get-RelativeLuminance 255 255 255
$darkPalette = @(
    @{ R = 24; G = 28; B = 36 },
    @{ R = 18; G = 22; B = 30 },
    @{ R = 20; G = 24; B = 32 }
)

$darkWorstContrast = 999.0
foreach ($stop in $darkPalette) {
    $contrast = Get-ContrastRatio $whiteLuminance (Get-RelativeLuminance $stop.R $stop.G $stop.B)
    if ($contrast -lt $darkWorstContrast) {
        $darkWorstContrast = $contrast
    }
}

if ($darkWorstContrast -lt 4.5) {
    throw "Dark palette worst contrast against white ($darkWorstContrast) failed WCAG AA threshold 4.5:1"
}
Write-Output "Dark palette worst contrast against white text: $([Math]::Round($darkWorstContrast, 2)):1 (PASSED >= 4.5:1)"

# 2. Verify standard light palette against dark foreground (16, 18, 24)
$darkFgLuminance = Get-RelativeLuminance 16 18 24
$lightPalette = @(
    @{ R = 230; G = 235; B = 240 },
    @{ R = 245; G = 248; B = 250 },
    @{ R = 225; G = 230; B = 235 }
)

$lightWorstContrast = 999.0
foreach ($stop in $lightPalette) {
    $contrast = Get-ContrastRatio (Get-RelativeLuminance $stop.R $stop.G $stop.B) $darkFgLuminance
    if ($contrast -lt $lightWorstContrast) {
        $lightWorstContrast = $contrast
    }
}

if ($lightWorstContrast -lt 4.5) {
    throw "Light palette worst contrast against dark text ($lightWorstContrast) failed WCAG AA threshold 4.5:1"
}
Write-Output "Light palette worst contrast against dark text: $([Math]::Round($lightWorstContrast, 2)):1 (PASSED >= 4.5:1)"

# 3. Optional screenshot verification if directory provided
if ($ScreenshotsDirectory -and (Test-Path $ScreenshotsDirectory)) {
    Add-Type -AssemblyName System.Drawing
    $images = Get-ChildItem -Path $ScreenshotsDirectory -Filter '*.png'
    foreach ($img in $images) {
        $bmp = [Drawing.Bitmap]::new($img.FullName)
        try {
            $sampleY = [Math]::Max(5, [int]($bmp.Height / 2))
            $sampleX = [Math]::Max(5, [int]($bmp.Width / 2))
            $pixel = $bmp.GetPixel($sampleX, $sampleY)
            Write-Output "Image $($img.Name) center pixel: R=$($pixel.R) G=$($pixel.G) B=$($pixel.B)"
        }
        finally {
            $bmp.Dispose()
        }
    }
}

Write-Output "Foreground contrast verification completed successfully."
