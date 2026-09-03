$ErrorActionPreference = 'Stop'

$workspace = Split-Path -Parent $PSScriptRoot
$sourcePath =
    Join-Path $workspace 'mods\adaptive-taskbar-morph.wh.cpp'
$requiredFiles = @(
    'README.md',
    'README.ru.md',
    'CHANGELOG.md',
    'LICENSE',
    '.gitignore',
    '.github\workflows\validate.yml',
    '.github\ISSUE_TEMPLATE\bug-report.yml',
    '.github\ISSUE_TEMPLATE\feature-request.yml',
    '.github\ISSUE_TEMPLATE\config.yml',
    'assets\hero.gif',
    'assets\hero-static.png',
    'assets\presets.png',
    'assets\presets\adaptive-morph.png',
    'assets\presets\minimal.png',
    'assets\presets\always-capsules.png',
    'assets\presets\always-full-bar.png',
    'assets\screenshots\desktop.png',
    'assets\screenshots\windowed.png',
    'assets\screenshots\maximized.png',
    'assets\screenshots\capsules.png',
    'assets\screenshots\full-bar.png',
    'assets\screenshots\windows-default.png',
    'assets\screenshots\transparent.png',
    'assets\screenshots\adaptive-cool.png',
    'assets\screenshots\adaptive-warm.png',
    'assets\screenshots\adaptive-mixed.png',
    'mods\adaptive-taskbar-morph.wh.cpp'
)

foreach ($relativePath in $requiredFiles) {
    $path = Join-Path $workspace $relativePath
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
        throw "Required public file is missing: $relativePath"
    }
}

$source = Get-Content -LiteralPath $sourcePath -Raw
$requiredSourcePatterns = @(
    '(?m)^// @id\s+adaptive-taskbar-morph\r?$',
    '(?m)^// @name\s+Adaptive Taskbar Morph\r?$',
    '(?m)^// @version\s+1\.0\.0\r?$',
    '(?m)^// @github\s+https://github\.com/PalPalych5\r?$',
    '(?m)^// @license\s+GPL-3\.0\r?$',
    '// ==WindhawkModReadme==',
    '// ==WindhawkModSettings==',
    '// ==/WindhawkModSettings==',
    '- preset: adaptiveMorph',
    '- adaptiveColorOnly: Adaptive Color Only',
    '- scenes:',
    '- adaptiveProfile: balanced',
    '- topLine: neutral',
    '- animationPolicy: followWindows',
    '- capsuleAppearance:',
    '- fullBarAppearance:',
    '- staticColor: "#101218"',
    '- fallbackColor: "#101218"',
    '- topLineOverrides:',
    '- behavior:',
    '- captureGracePeriodMs: 3000',
    '- advanced:',
    '- foregroundOverride: automatic'
)

foreach ($pattern in $requiredSourcePatterns) {
    if ($source -notmatch $pattern) {
        throw "Source contract is missing pattern: $pattern"
    }
}

if ($source -match '(?m)^// @id\s+morphing-frostyglass-taskbar\r?$') {
    throw 'Legacy mod id is present in the public metadata'
}

$officialFileName =
    ([regex]::Match(
        $source,
        '(?m)^// @id\s+([a-z0-9-]+)\r?$'
    )).Groups[1].Value +
    '.wh.cpp'
if ((Split-Path -Leaf $sourcePath) -ne $officialFileName) {
    throw "Source filename doesn't match mod id: $officialFileName"
}

Write-Output 'Public mod structure and metadata are valid'
