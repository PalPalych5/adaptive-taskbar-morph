$ErrorActionPreference = 'Stop'

$workspace = Split-Path -Parent $PSScriptRoot
$sourcePath = Join-Path $workspace 'mods\adaptive-taskbar-palette.wh.cpp'
$source = Get-Content -LiteralPath $sourcePath -Raw -Encoding UTF8

function Assert-Match([string]$Text, [string]$Pattern, [string]$Message) {
    if ($Text -notmatch $Pattern) {
        throw $Message
    }
}

Assert-Match $source '@id\s+adaptive-taskbar-palette' 'Palette mod id is missing'
Assert-Match $source '@version\s+1\.0\.0' 'Palette version must be 1.0.0'
Assert-Match $source 'Tag\(winrt::box_value\(static_cast<int>\(targetScene\)\)\)' `
    'AdaptivePaletteState must publish the effective scene as Tag 0/1/2'

$scenes = @('Desktop', 'Windowed', 'Maximized')
$roles = @('Bar', 'Main', 'Tray')
foreach ($scene in $scenes) {
    foreach ($role in $roles) {
        $name = "AdaptivePalette${scene}${role}"
        Assert-Match $source ([regex]::Escape($name)) "Missing public surface $name"
    }
}

$forbiddenSourcePatterns = @(
    'root\.Background\s*\(',
    'tray\.Background\s*\(',
    'backgroundFill\.Fill\s*\(',
    'fullParent\.Background\s*\(',
    'AdaptivePaletteBarDesktop',
    'sampleInterval'
)
foreach ($pattern in $forbiddenSourcePatterns) {
    if ($source -match $pattern) {
        throw "Forbidden Palette ownership or obsolete contract found: $pattern"
    }
}

$adapterRoot = Join-Path $workspace 'styler-configs'
$adapters = @(
    'translucent-taskbar-adaptive.yaml',
    'dock-like-adaptive.yaml',
    'frosty-glass-adaptive.yaml',
    'author-template.yaml'
)
foreach ($adapter in $adapters) {
    $path = Join-Path $adapterRoot $adapter
    $text = Get-Content -LiteralPath $path -Raw -Encoding UTF8
    foreach ($scene in $scenes) {
        foreach ($role in $roles) {
            $name = "AdaptivePalette${scene}${role}"
            Assert-Match $text ([regex]::Escape($name)) "${adapter}: missing $name"
        }
    }

    $currentTarget = ''
    foreach ($line in Get-Content -LiteralPath $path -Encoding UTF8) {
        if ($line -match '^\s*-\s+target:\s+"([^"]+)"') {
            $currentTarget = $Matches[1]
            continue
        }
        if ($currentTarget -like '*AdaptivePalette*' -and
            $line -match '"(?:Background|Opacity)\s*[:=]') {
            throw "${adapter}: Palette-owned property assigned for $currentTarget"
        }
    }
}

Write-Output 'Adaptive Taskbar Palette structure and ownership checks passed.'
