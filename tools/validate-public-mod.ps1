$ErrorActionPreference = 'Stop'

$workspace = Split-Path -Parent $PSScriptRoot
$sourcePath =
    Join-Path $workspace 'mods\adaptive-taskbar-morph.wh.cpp'
$requiredFiles = @(
    'README.md',
    'README.ru.md',
    'CHANGELOG.md',
    'CONTRIBUTING.md',
    'SECURITY.md',
    'LICENSE',
    '.gitignore',
    '.github\workflows\validate.yml',
    '.github\PULL_REQUEST_TEMPLATE.md',
    '.github\ISSUE_TEMPLATE\bug-report.yml',
    '.github\ISSUE_TEMPLATE\feature-request.yml',
    '.github\ISSUE_TEMPLATE\config.yml',
    'docs\competitor-analysis.md',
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
    'assets\screenshots\adaptive-color-only.png',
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

$forbiddenSourcePatterns = @(
    @{ Pattern = 'adaptive-taskbar-morph-runtime\.log'; Reason = 'Legacy custom runtime log file path is forbidden; use Wh_Log' },
    @{ Pattern = '(?m)^\s*-\s*debugLogging\s*:'; Reason = 'Custom debugLogging setting is forbidden; Windhawk provides built-in logging' },
    @{ Pattern = '\bRuntimeTrace\s*\('; Reason = 'Custom RuntimeTrace logger is forbidden; use Wh_Log' },
    @{ Pattern = 'ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST'; Reason = 'Test harness preprocessor guards are forbidden in production mod source' }
)

foreach ($entry in $forbiddenSourcePatterns) {
    if ($source -match $entry.Pattern) {
        throw "Source contract violation: $($entry.Reason)"
    }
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
