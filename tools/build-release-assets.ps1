$ErrorActionPreference = 'Stop'

. (Join-Path $PSScriptRoot 'showcase-capture-support.ps1')
. (Join-Path $PSScriptRoot 'always-preset-capture-support.ps1')

$workspace = Split-Path -Parent $PSScriptRoot
$captures = Join-Path $workspace '.local\captures'
$modeCaptures = Join-Path $captures 'modes'
$transitionCaptures = Join-Path $captures 'showcase-transition'
$adaptiveCaptures = Join-Path $captures 'adaptive'
$assets = Join-Path $workspace 'assets'
$screenshots = Join-Path $assets 'screenshots'
$presetAssets = Join-Path $assets 'presets'
$temporary = Join-Path $workspace '.local\asset-build'
$staging = Join-Path $temporary 'staging'
$stagedScreenshots = Join-Path $staging 'screenshots'
$stagedPresetAssets = Join-Path $staging 'presets'
$magick = (Get-Command magick -ErrorAction Stop).Source

New-Item -ItemType Directory -Path $temporary -Force | Out-Null
$expectedStagingRoot =
    [IO.Path]::GetFullPath((Join-Path $workspace '.local\asset-build\staging'))
if ([IO.Path]::GetFullPath($staging) -ne $expectedStagingRoot) {
    throw "Refusing to reset unexpected staging directory: $staging"
}
if (Test-Path -LiteralPath $staging) {
    Remove-Item -LiteralPath $staging -Recurse -Force
}
New-Item -ItemType Directory -Path $stagedScreenshots -Force |
    Out-Null
New-Item -ItemType Directory -Path $stagedPresetAssets -Force |
    Out-Null

$requiredCaptures = @(
    (Join-Path $captures 'desktop.png'),
    (Join-Path $captures 'windowed.png'),
    (Join-Path $captures 'maximized.png'),
    (Join-Path $modeCaptures 'capsules.png'),
    (Join-Path $modeCaptures 'full-bar.png'),
    (Join-Path $modeCaptures 'windows-default.png'),
    (Join-Path $modeCaptures 'transparent.png'),
    (Join-Path $adaptiveCaptures 'cool.png'),
    (Join-Path $adaptiveCaptures 'warm.png'),
    (Join-Path $adaptiveCaptures 'mixed.png')
)
$alwaysPresetMatrix =
    @(Get-AlwaysPresetCaptureMatrix -Workspace $workspace)
$alwaysPresetCaptures = @(
    foreach ($preset in $alwaysPresetMatrix) {
        $preset.Scenes.Path
    }
)
foreach ($requiredCapture in $requiredCaptures) {
    if (-not (Test-Path -LiteralPath $requiredCapture -PathType Leaf)) {
        throw "Required real capture is missing: $requiredCapture"
    }
}
foreach ($requiredCapture in $alwaysPresetCaptures) {
    if (-not (Test-Path -LiteralPath $requiredCapture -PathType Leaf)) {
        throw (
            "Required Always preset capture is missing: " +
            $requiredCapture
        )
    }
}

& (Join-Path $PSScriptRoot 'verify-adaptive-pixels.ps1') `
    -InputDirectory $adaptiveCaptures
& (Join-Path $PSScriptRoot 'test-always-preset-captures.ps1')
& (Join-Path $PSScriptRoot 'verify-always-preset-captures.ps1') `
    -InputDirectory (Join-Path $captures 'presets')

$publicScreenshots = @{
    'desktop.png' = $requiredCaptures[0]
    'windowed.png' = $requiredCaptures[1]
    'maximized.png' = $requiredCaptures[2]
    'capsules.png' = $requiredCaptures[3]
    'full-bar.png' = $requiredCaptures[4]
    'windows-default.png' = $requiredCaptures[5]
    'transparent.png' = $requiredCaptures[6]
    'adaptive-cool.png' = $requiredCaptures[7]
    'adaptive-warm.png' = $requiredCaptures[8]
    'adaptive-mixed.png' = $requiredCaptures[9]
}
foreach ($name in $publicScreenshots.Keys) {
    Copy-Item -LiteralPath $publicScreenshots[$name] `
        -Destination (Join-Path $stagedScreenshots $name) -Force
}

function Invoke-Magick([string[]]$Arguments) {
    & $magick @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "ImageMagick failed with exit code $LASTEXITCODE"
    }
}

function New-SceneCard(
    [string]$Label,
    [string]$Source,
    [string]$Destination
) {
    $safeLabel = $Label -replace '[^A-Za-z0-9_-]', '-'
    $strip = Join-Path $temporary "$safeLabel-strip.png"
    Invoke-Magick @(
        $Source,
        '-resize', '1504x176!',
        $strip
    )
    Invoke-Magick @(
        '-size', '1504x212',
        'xc:#121827',
        '-fill', '#E2E8F0',
        '-font', 'Segoe-UI-Semibold',
        '-pointsize', '24',
        '-gravity', 'NorthWest',
        '-annotate', '+22+10', $Label,
        $strip,
        '-gravity', 'South',
        '-composite',
        $Destination
    )
}

$heroHeader = Join-Path $temporary 'hero-header.png'
Invoke-Magick @(
    '-size', '1600x126',
    'xc:#080B14',
    '-fill', '#F8FAFC',
    '-font', 'Segoe-UI-Semibold',
    '-pointsize', '52',
    '-gravity', 'NorthWest',
    '-annotate', '+48+24', 'Adaptive Taskbar Morph',
    '-fill', '#94A3B8',
    '-font', 'Segoe-UI',
    '-pointsize', '24',
    '-annotate', '+50+84',
    'Three scenes. A gradient that follows visible content.',
    $heroHeader
)

$sceneCards = @()
foreach ($scene in @(
        @('DESKTOP / CAPSULES', $requiredCaptures[0]),
        @('WINDOWED / CAPSULES', $requiredCaptures[1])
    )) {
    $cardName = $scene[0] -replace '[^A-Za-z0-9_-]', '-'
    $card = Join-Path $temporary "$cardName-card.png"
    New-SceneCard $scene[0] $scene[1] $card
    $sceneCards += $card
}
function New-AdaptiveCard(
    [string]$Label,
    [string]$Source,
    [string]$Destination
) {
    $safeLabel = $Label -replace '[^A-Za-z0-9_-]', '-'
    $strip = Join-Path $temporary "$safeLabel-adaptive-strip.png"
    Invoke-Magick @(
        $Source,
        '-gravity', 'South',
        '-crop', 'x124+0+0',
        '+repage',
        '-resize', '1504x121!',
        $strip
    )
    Invoke-Magick @(
        '-size', '1504x154',
        'xc:#121827',
        '-fill', '#F8FAFC',
        '-font', 'Segoe-UI-Semibold',
        '-pointsize', '24',
        '-gravity', 'NorthWest',
        '-annotate', '+20+8', $Label,
        $strip,
        '-gravity', 'South',
        '-composite',
        $Destination
    )
}

$adaptiveCards = @()
foreach ($adaptive in @(
        @('COOL / SOURCE ABOVE / ADAPTIVE BAR BELOW', $requiredCaptures[7]),
        @('WARM / SOURCE ABOVE / ADAPTIVE BAR BELOW', $requiredCaptures[8]),
        @('MIXED / SOURCE ABOVE / ADAPTIVE BAR BELOW', $requiredCaptures[9])
    )) {
    $cardName = $adaptive[0] -replace '[^A-Za-z0-9_-]', '-'
    $card = Join-Path $temporary "$cardName-adaptive-card.png"
    New-AdaptiveCard $adaptive[0] $adaptive[1] $card
    $adaptiveCards += $card
}
Invoke-Magick @(
    $heroHeader,
    $sceneCards[0],
    $sceneCards[1],
    $adaptiveCards[0],
    $adaptiveCards[1],
    $adaptiveCards[2],
    '-background', '#080B14',
    '-gravity', 'Center',
    '-append',
    (Join-Path $staging 'hero-static.png')
)

function New-PresetSceneCell(
    [string]$Scene,
    [string]$Mode,
    [string]$Source,
    [string]$Destination
) {
    $safeName = "$Scene-$Mode" -replace '[^A-Za-z0-9_-]', '-'
    $preview = Join-Path $temporary "$safeName-preset-preview.png"
    Invoke-Magick @(
        $Source,
        '-resize', '552x110',
        '-background', '#090D18',
        '-gravity', 'South',
        '-extent', '552x110',
        $preview
    )
    Invoke-Magick @(
        '-size', '552x158',
        'xc:#0D1320',
        '-fill', '#F8FAFC',
        '-font', 'Segoe-UI-Semibold',
        '-pointsize', '19',
        '-gravity', 'NorthWest',
        '-annotate', '+16+10', $Scene.ToUpperInvariant(),
        '-fill', '#94A3B8',
        '-font', 'Segoe-UI',
        '-pointsize', '17',
        '-gravity', 'NorthEast',
        '-annotate', '+16+11', $Mode,
        $preview,
        '-gravity', 'South',
        '-composite',
        $Destination
    )
}

function New-PresetRow(
    [string]$Name,
    [string]$Description,
    [object[]]$Scenes,
    [string]$Destination
) {
    if ($Scenes.Count -ne 3) {
        throw "Preset '$Name' must define exactly three scenes"
    }

    $cells = @()
    for ($sceneIndex = 0; $sceneIndex -lt $Scenes.Count; $sceneIndex++) {
        $scene = $Scenes[$sceneIndex]
        $cell = Join-Path $temporary (
            'preset-{0}-{1}.png' -f (
                $Name -replace '[^A-Za-z0-9_-]', '-'
            ), $sceneIndex
        )
        New-PresetSceneCell `
            -Scene $scene[0] `
            -Mode $scene[1] `
            -Source $scene[2] `
            -Destination $cell
        $cells += $cell
    }

    $sceneStrip = Join-Path $temporary (
        'preset-{0}-scenes.png' -f (
            $Name -replace '[^A-Za-z0-9_-]', '-'
        )
    )
    Invoke-Magick @(
        $cells[0],
        '(',
        '-size', '18x158',
        'xc:#080B14',
        ')',
        $cells[1],
        '(',
        '-size', '18x158',
        'xc:#080B14',
        ')',
        $cells[2],
        '+append',
        $sceneStrip
    )

    $rowHeader = Join-Path $temporary (
        'preset-{0}-header.png' -f (
            $Name -replace '[^A-Za-z0-9_-]', '-'
        )
    )
    Invoke-Magick @(
        '-size', '1692x88',
        'xc:#121827',
        '-fill', '#F8FAFC',
        '-font', 'Segoe-UI-Semibold',
        '-pointsize', '30',
        '-gravity', 'NorthWest',
        '-annotate', '+0+10', $Name,
        '-fill', '#94A3B8',
        '-font', 'Segoe-UI',
        '-pointsize', '19',
        '-annotate', '+0+52', $Description,
        $rowHeader
    )

    $rowContent = Join-Path $temporary (
        'preset-{0}-content.png' -f (
            $Name -replace '[^A-Za-z0-9_-]', '-'
        )
    )
    Invoke-Magick @(
        $rowHeader,
        $sceneStrip,
        '-background', '#121827',
        '-append',
        $rowContent
    )
    Invoke-Magick @(
        '-size', '1800x270',
        'xc:#121827',
        $rowContent,
        '-gravity', 'Center',
        '-composite',
        $Destination
    )
}

function New-PresetDetailScene(
    [string]$Scene,
    [string]$Mode,
    [string]$Source,
    [string]$Destination
) {
    $safeName = "$Scene-$Mode-detail" -replace '[^A-Za-z0-9_-]', '-'
    $preview = Join-Path $temporary "$safeName.png"
    Invoke-Magick @(
        $Source,
        '-resize', '1504x188',
        '-background', '#090D18',
        '-gravity', 'South',
        '-extent', '1504x188',
        $preview
    )
    Invoke-Magick @(
        '-size', '1504x232',
        'xc:#0D1320',
        '-fill', '#F8FAFC',
        '-font', 'Segoe-UI-Semibold',
        '-pointsize', '24',
        '-gravity', 'NorthWest',
        '-annotate', '+18+9', $Scene.ToUpperInvariant(),
        '-fill', '#94A3B8',
        '-font', 'Segoe-UI',
        '-pointsize', '22',
        '-gravity', 'NorthEast',
        '-annotate', '+18+10', $Mode,
        $preview,
        '-gravity', 'South',
        '-composite',
        $Destination
    )
}

function New-PresetDetailCard(
    [string]$Name,
    [string]$Description,
    [object[]]$Scenes,
    [string]$Destination
) {
    if ($Scenes.Count -ne 3) {
        throw "Preset '$Name' must define exactly three scenes"
    }

    $header = Join-Path $temporary (
        'preset-detail-{0}-header.png' -f (
            $Name -replace '[^A-Za-z0-9_-]', '-'
        )
    )
    Invoke-Magick @(
        '-size', '1504x104',
        'xc:#121827',
        '-fill', '#F8FAFC',
        '-font', 'Segoe-UI-Semibold',
        '-pointsize', '34',
        '-gravity', 'NorthWest',
        '-annotate', '+0+8', $Name,
        '-fill', '#94A3B8',
        '-font', 'Segoe-UI',
        '-pointsize', '21',
        '-annotate', '+0+57', $Description,
        $header
    )

    $sceneCards = @()
    for ($sceneIndex = 0; $sceneIndex -lt $Scenes.Count; $sceneIndex++) {
        $scene = $Scenes[$sceneIndex]
        $sceneCard = Join-Path $temporary (
            'preset-detail-{0}-{1}.png' -f (
                $Name -replace '[^A-Za-z0-9_-]', '-'
            ), $sceneIndex
        )
        New-PresetDetailScene `
            -Scene $scene[0] `
            -Mode $scene[1] `
            -Source $scene[2] `
            -Destination $sceneCard
        $sceneCards += $sceneCard
    }

    $spacer = Join-Path $temporary 'preset-detail-spacer.png'
    if (-not (Test-Path -LiteralPath $spacer)) {
        Invoke-Magick @('-size', '1504x14', 'xc:#080B14', $spacer)
    }
    $content = Join-Path $temporary (
        'preset-detail-{0}-content.png' -f (
            $Name -replace '[^A-Za-z0-9_-]', '-'
        )
    )
    Invoke-Magick @(
        $header,
        $sceneCards[0],
        $spacer,
        $sceneCards[1],
        $spacer,
        $sceneCards[2],
        '-background', '#080B14',
        '-append',
        $content
    )
    Invoke-Magick @(
        '-size', '1600x876',
        'xc:#080B14',
        $content,
        '-gravity', 'Center',
        '-composite',
        $Destination
    )
}

$presetDefinitions = @(
    @(
        'Adaptive Morph',
        'Balanced adaptation for everyday use.',
        @(
            @('Desktop', 'Capsules', $requiredCaptures[0]),
            @('Windowed', 'Capsules', $requiredCaptures[1]),
            @('Maximized', 'Full bar', $requiredCaptures[2])
        ),
        'adaptive-morph.png'
    ),
    @(
        'Minimal',
        'A clear desktop with adaptive emphasis when needed.',
        @(
            @('Desktop', 'Transparent', $requiredCaptures[6]),
            @('Windowed', 'Capsules', $requiredCaptures[1]),
            @('Maximized', 'Full bar', $requiredCaptures[2])
        ),
        'minimal.png'
    ),
    @(
        'Always Capsules',
        'Compact separated surfaces in every scene.',
        @(
            @(
                'Desktop',
                'Capsules',
                $alwaysPresetMatrix[0].Scenes[0].Path
            ),
            @(
                'Windowed',
                'Capsules',
                $alwaysPresetMatrix[0].Scenes[1].Path
            ),
            @(
                'Maximized',
                'Capsules',
                $alwaysPresetMatrix[0].Scenes[2].Path
            )
        ),
        'always-capsules.png'
    ),
    @(
        'Always Full bar',
        'A continuous adaptive bar in every scene.',
        @(
            @(
                'Desktop',
                'Full bar',
                $alwaysPresetMatrix[1].Scenes[0].Path
            ),
            @(
                'Windowed',
                'Full bar',
                $alwaysPresetMatrix[1].Scenes[1].Path
            ),
            @(
                'Maximized',
                'Full bar',
                $alwaysPresetMatrix[1].Scenes[2].Path
            )
        ),
        'always-full-bar.png'
    )
)
$presetRows = @()
$presetCellCount = 0
for ($index = 0; $index -lt $presetDefinitions.Count; $index++) {
    $definition = $presetDefinitions[$index]
    $presetCellCount += $definition[2].Count
    $row = Join-Path $temporary "preset-row-$index.png"
    New-PresetRow `
        -Name $definition[0] `
        -Description $definition[1] `
        -Scenes $definition[2] `
        -Destination $row
    $presetRows += $row
}
if ($presetCellCount -ne 12) {
    throw "Expected 12 preset scene cells, found $presetCellCount"
}
$presetDetailPaths = @()
foreach ($definition in $presetDefinitions) {
    $detailPath = Join-Path $stagedPresetAssets $definition[3]
    New-PresetDetailCard `
        -Name $definition[0] `
        -Description $definition[1] `
        -Scenes $definition[2] `
        -Destination $detailPath
    $detailDimensions = & $magick identify -format '%wx%h' $detailPath
    if ($LASTEXITCODE -ne 0 -or $detailDimensions -ne '1600x876') {
        throw (
            "Preset detail dimensions are invalid for $($definition[0]): " +
            "expected=1600x876 actual=$detailDimensions"
        )
    }
    $presetDetailPaths += $detailPath
}
$presetHeader = Join-Path $temporary 'preset-header.png'
Invoke-Magick @(
    '-size', '1800x126',
    'xc:#080B14',
    '-fill', '#F8FAFC',
    '-font', 'Segoe-UI-Semibold',
    '-pointsize', '44',
    '-gravity', 'NorthWest',
    '-annotate', '+32+26', 'Four presets, manual overrides included',
    $presetHeader
)
$stagedPresets = Join-Path $staging 'presets.png'
Invoke-Magick @(
    $presetHeader,
    $presetRows[0],
    $presetRows[1],
    $presetRows[2],
    $presetRows[3],
    '-background', '#080B14',
    '-append',
    $stagedPresets
)
$presetDimensions = & $magick identify -format '%wx%h' $stagedPresets
if ($LASTEXITCODE -ne 0 -or $presetDimensions -ne '1800x1206') {
    throw (
        'Preset showcase dimensions are invalid: expected=1800x1206 ' +
        "actual=$presetDimensions"
    )
}

$timeline = Get-ShowcaseTimeline
$transitionFrames = @(
    Get-ChildItem -LiteralPath $transitionCaptures -Filter '*.bmp' |
        Sort-Object Name |
        Select-Object -ExpandProperty FullName
)
if ($transitionFrames.Count -ne $timeline.FrameCount) {
    throw (
        "Expected $($timeline.FrameCount) real transition frames, " +
        "found $($transitionFrames.Count)"
    )
}
$stagedGif = Join-Path $staging 'hero.gif'
$gifArguments = @('-loop', '0')
for ($index = 0; $index -lt $transitionFrames.Count; $index++) {
    $delay = Get-ShowcaseGifDelayCentiseconds `
        -FrameIndex ($index + 1)
    $gifArguments += @('-delay', "$delay", $transitionFrames[$index])
}
$gifArguments += @(
    '-resize', '960x150!',
    '-dither', 'None',
    '-colors', '256',
    '-layers', 'Optimize',
    $stagedGif
)
Invoke-Magick $gifArguments

$delayOutput = (
    & $magick identify -format '%T\n' $stagedGif |
        Out-String
)
if ($LASTEXITCODE -ne 0) {
    throw 'ImageMagick could not inspect staged GIF delays'
}
$delayValues = @(
    $delayOutput -split '\r?\n' |
        Where-Object { $_ -match '^\d+$' } |
        ForEach-Object { [int]$_ }
)
if ($delayValues.Count -ne $timeline.FrameCount) {
    throw (
        "Expected $($timeline.FrameCount) encoded GIF delays, " +
        "found $($delayValues.Count)"
    )
}
for ($index = 0; $index -lt $delayValues.Count; $index++) {
    $expectedDelay = Get-ShowcaseGifDelayCentiseconds `
        -FrameIndex ($index + 1)
    if ($delayValues[$index] -ne $expectedDelay) {
        throw (
            "GIF delay mismatch at frame $($index + 1): " +
            "expected=$expectedDelay actual=$($delayValues[$index])"
        )
    }
}
if (($delayValues | Measure-Object -Sum).Sum -ne 900) {
    throw 'Encoded GIF duration is not exactly nine seconds'
}

$dimensionOutput = (
    & $magick $stagedGif -coalesce -format '%wx%h\n' 'info:' |
        Out-String
)
if ($LASTEXITCODE -ne 0) {
    throw 'ImageMagick could not coalesce the staged GIF'
}
$dimensions = @(
    $dimensionOutput -split '\r?\n' |
        Where-Object { $_ -match '^\d+x\d+$' }
)
if ($dimensions.Count -ne $timeline.FrameCount -or
    @($dimensions | Where-Object { $_ -ne '960x150' }).Count -gt 0) {
    throw 'Coalesced GIF frames are not all 960x150'
}

& (Join-Path $PSScriptRoot 'verify-showcase-motion.ps1') `
    -InputDirectory $transitionCaptures

New-Item -ItemType Directory -Path $assets -Force | Out-Null
New-Item -ItemType Directory -Path $screenshots -Force | Out-Null
New-Item -ItemType Directory -Path $presetAssets -Force | Out-Null
$publishBackup = Join-Path $temporary 'publish-backup'
if (Test-Path -LiteralPath $publishBackup) {
    Remove-Item -LiteralPath $publishBackup -Recurse -Force
}
New-Item -ItemType Directory -Path $publishBackup -Force | Out-Null
$publishItems = [Collections.Generic.List[object]]::new()
foreach ($assetName in @('hero-static.png', 'presets.png', 'hero.gif')) {
    $publishItems.Add([pscustomobject]@{
        Source = Join-Path $staging $assetName
        Destination = Join-Path $assets $assetName
        Backup = Join-Path $publishBackup "asset-$assetName"
        Existed = Test-Path -LiteralPath (Join-Path $assets $assetName)
    })
}
foreach ($screenshot in
    @(Get-ChildItem -LiteralPath $stagedScreenshots -File)) {
    $publishItems.Add([pscustomobject]@{
        Source = $screenshot.FullName
        Destination = Join-Path $screenshots $screenshot.Name
        Backup = Join-Path $publishBackup (
            "screenshot-$($screenshot.Name)"
        )
        Existed = Test-Path -LiteralPath (
            Join-Path $screenshots $screenshot.Name
        )
    })
}
foreach ($presetDetail in
    @(Get-ChildItem -LiteralPath $stagedPresetAssets -File)) {
    $publishItems.Add([pscustomobject]@{
        Source = $presetDetail.FullName
        Destination = Join-Path $presetAssets $presetDetail.Name
        Backup = Join-Path $publishBackup (
            "preset-$($presetDetail.Name)"
        )
        Existed = Test-Path -LiteralPath (
            Join-Path $presetAssets $presetDetail.Name
        )
    })
}
foreach ($item in $publishItems) {
    if ($item.Existed) {
        Copy-Item -LiteralPath $item.Destination `
            -Destination $item.Backup -Force
    }
}
try {
    foreach ($item in $publishItems) {
        Copy-Item -LiteralPath $item.Source `
            -Destination $item.Destination -Force
    }
}
catch {
    $publishFailure = $_
    foreach ($item in $publishItems) {
        if ($item.Existed) {
            Copy-Item -LiteralPath $item.Backup `
                -Destination $item.Destination -Force
        }
        elseif (Test-Path -LiteralPath $item.Destination) {
            Remove-Item -LiteralPath $item.Destination -Force
        }
    }
    throw $publishFailure
}

Write-Output 'Built real-capture release assets:'
$builtAssetPaths = @(
    (Join-Path $assets 'hero-static.png')
    (Join-Path $assets 'presets.png')
    (Join-Path $assets 'hero.gif')
)
$builtAssetPaths += @(
    $presetDefinitions |
        ForEach-Object { Join-Path $presetAssets $_[3] }
)
Get-Item -LiteralPath $builtAssetPaths |
    Select-Object FullName, Length
