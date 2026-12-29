$ErrorActionPreference = 'Stop'

$sitePath = Join-Path $PSScriptRoot 'showcase-site\index.html'

function Assert-True {
    param(
        [bool]$Condition,
        [string]$Message
    )

    if (-not $Condition) {
        throw $Message
    }
}

Assert-True (Test-Path -LiteralPath $sitePath -PathType Leaf) `
    'Showcase entry point is missing: tools/showcase-site/index.html'

$html = Get-Content -LiteralPath $sitePath -Raw -Encoding UTF8
$sceneNames = @(
    'news',
    'video',
    'shop',
    'map',
    'music',
    'chat',
    'dashboard',
    'code',
    'portfolio',
    'documents',
    'calibration'
)

foreach ($sceneName in $sceneNames) {
    Assert-True ($html -match ('data-scene=["'']' + $sceneName + '["'']')) `
        "Missing public showcase scene: $sceneName"
}

Assert-True (($html | Select-String -Pattern 'data-scene=' -AllMatches).
        Matches.Count -eq $sceneNames.Count) `
    "Expected exactly $($sceneNames.Count) showcase scenes"
Assert-True ($html -match 'min-height:\s*(100vh|100svh)') `
    'Every showcase scene must occupy at least one viewport'
Assert-True ($html -match 'URLSearchParams\s*\(\s*location\.search\s*\)') `
    'Showcase must read the autoplay query parameter'
Assert-True ($html -match 'get\s*\(\s*[''\"]autoplay[''\"]\s*\)') `
    'Showcase must expose ?autoplay=1'
Assert-True ($html -match 'case\s+[''\"]Space[''\"]') `
    'Space must toggle autoplay pause'
Assert-True ($html -match 'case\s+[''\"]ArrowLeft[''\"]') `
    'ArrowLeft must select the previous scene'
Assert-True ($html -match 'case\s+[''\"]ArrowRight[''\"]') `
    'ArrowRight must select the next scene'
Assert-True ($html -match 'case\s+[''\"]Escape[''\"]') `
    'Escape must exit autoplay'
Assert-True ($html -match 'id=["'']play-toggle["'']') `
    'A visible autoplay control is required'
Assert-True ($html -match 'id=["'']restart["'']') `
    'A visible restart control is required'
Assert-True ($html -match '<svg\b') `
    'Showcase imagery must include an embedded SVG'
Assert-True ($html -notmatch '(src|href)\s*=\s*["'']https?://') `
    'Showcase must not depend on remote assets or links'
Assert-True ($html -match 'prefers-reduced-motion:\s*reduce') `
    'Showcase must respect reduced-motion preferences'
$cyrillicPattern = '[{0}-{1}]' -f [char]0x0400, [char]0x04FF
Assert-True ($html -notmatch $cyrillicPattern) `
    'Published showcase copy must be English-only'
Assert-True ($html -notmatch 'scroll-snap-type|scroll-behavior:smooth|sceneHold') `
    'Autoplay must not snap, invoke CSS smooth scrolling, or hold between scenes'
Assert-True ($html -match 'id=["'']speed["'']') `
    'Showcase must expose a scroll speed control'
Assert-True ($html -match 'requestAnimationFrame') `
    'Slow scene movement must use a deterministic animation loop'

Write-Output 'showcase site public contract passed'
