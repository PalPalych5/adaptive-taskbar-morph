param(
    [string]$InputDirectory
)

$ErrorActionPreference = 'Stop'

Add-Type -AssemblyName System.Drawing

$workspace = Split-Path -Parent $PSScriptRoot
if (-not $InputDirectory) {
    $InputDirectory =
        Join-Path $workspace '.local\captures\presets'
}

$presetSlugs = @('always-capsules', 'always-full-bar')
$sceneNames = @('desktop', 'windowed', 'maximized')
$files = @{}
foreach ($presetSlug in $presetSlugs) {
    $files[$presetSlug] = @{}
    foreach ($sceneName in $sceneNames) {
        $path = Join-Path $InputDirectory `
            "$presetSlug\$sceneName.png"
        if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
            throw "Always preset capture is missing: $path"
        }
        $bitmap = [Drawing.Bitmap]::new($path)
        try {
            if ($bitmap.Width -ne 1920 -or $bitmap.Height -ne 240) {
                throw (
                    "Always preset capture must be 1920x240: " +
                    "$path is $($bitmap.Width)x$($bitmap.Height)"
                )
            }
        }
        finally {
            $bitmap.Dispose()
        }
        $files[$presetSlug][$sceneName] = $path
    }
}

function Get-SampledPixelDifferenceCount(
    [string]$FirstPath,
    [string]$SecondPath
) {
    $first = [Drawing.Bitmap]::new($FirstPath)
    $second = [Drawing.Bitmap]::new($SecondPath)
    try {
        $different = 0
        for ($y = 0; $y -lt $first.Height; $y += 8) {
            for ($x = 0; $x -lt $first.Width; $x += 8) {
                $a = $first.GetPixel($x, $y)
                $b = $second.GetPixel($x, $y)
                $distance =
                    [Math]::Abs([int]$a.R - [int]$b.R) +
                    [Math]::Abs([int]$a.G - [int]$b.G) +
                    [Math]::Abs([int]$a.B - [int]$b.B)
                if ($distance -ge 18) {
                    $different++
                }
            }
        }
        return $different
    }
    finally {
        $first.Dispose()
        $second.Dispose()
    }
}

function Get-TaskbarRowDifferenceCount([string]$Path) {
    $bitmap = [Drawing.Bitmap]::new($Path)
    try {
        $different = 0
        $topY = 20
        $bottomY = $bitmap.Height - 20
        for ($x = 0; $x -lt $bitmap.Width; $x += 2) {
            $top = $bitmap.GetPixel($x, $topY)
            $bottom = $bitmap.GetPixel($x, $bottomY)
            $distance =
                [Math]::Abs([int]$top.R - [int]$bottom.R) +
                [Math]::Abs([int]$top.G - [int]$bottom.G) +
                [Math]::Abs([int]$top.B - [int]$bottom.B)
            if ($distance -ge 24) {
                $different++
            }
        }
        return $different
    }
    finally {
        $bitmap.Dispose()
    }
}

foreach ($presetSlug in $presetSlugs) {
    foreach ($sceneName in $sceneNames) {
        $rowDifference = Get-TaskbarRowDifferenceCount `
            -Path $files[$presetSlug][$sceneName]
        if ($rowDifference -lt 300) {
            throw (
                "$presetSlug/$sceneName does not show a distinct taskbar " +
                "row: rowDifference=$rowDifference"
            )
        }
        Write-Output (
            "$presetSlug/$sceneName taskbarRowDifference=" +
            $rowDifference
        )
    }
    foreach ($pair in @(
            @('desktop', 'windowed'),
            @('windowed', 'maximized'),
            @('desktop', 'maximized')
        )) {
        $difference = Get-SampledPixelDifferenceCount `
            -FirstPath $files[$presetSlug][$pair[0]] `
            -SecondPath $files[$presetSlug][$pair[1]]
        if ($difference -lt 500) {
            throw (
                "$presetSlug scenes are visually duplicated: " +
                "$($pair[0])/$($pair[1]) sampledDifference=$difference"
            )
        }
        Write-Output (
            "$presetSlug $($pair[0])/$($pair[1]) " +
            "sampledDifference=$difference"
        )
    }
}

function Get-TaskbarPixel([string]$Path) {
    $bitmap = [Drawing.Bitmap]::new($Path)
    try {
        $pixel = $bitmap.GetPixel(
            [Math]::Max(10, [int]($bitmap.Width * 0.08)),
            [Math]::Max(10, $bitmap.Height - 30)
        )
        return '{0:X2}{1:X2}{2:X2}' -f `
            $pixel.R, $pixel.G, $pixel.B
    }
    finally {
        $bitmap.Dispose()
    }
}

$fullBarPixels = [Collections.Generic.List[string]]::new()
foreach ($sceneName in $sceneNames) {
    $pixel = Get-TaskbarPixel `
        -Path $files['always-full-bar'][$sceneName]
    Write-Output "always-full-bar $sceneName taskbarPixel=#$pixel"
    $fullBarPixels.Add($pixel)
}
if (@($fullBarPixels | Select-Object -Unique).Count -lt 3) {
    throw 'Always Full bar does not show three adaptive taskbar colors'
}

Write-Output 'always preset capture verification passed'
