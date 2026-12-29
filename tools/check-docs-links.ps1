$ErrorActionPreference = 'Stop'

$workspace = Split-Path -Parent $PSScriptRoot

$markdownFiles = [Collections.Generic.List[string]]::new()
foreach ($rootDoc in @(
    'README.md',
    'README.ru.md',
    'CHANGELOG.md',
    'CONTRIBUTING.md',
    'SECURITY.md',
    'AGENTS.md',
    'assets\README.md',
    'tools\showcase-site\README.md'
)) {
    $fullPath = Join-Path $workspace $rootDoc
    if (Test-Path -LiteralPath $fullPath -PathType Leaf) {
        $markdownFiles.Add($fullPath)
    }
}

$docsDir = Join-Path $workspace 'docs'
if (Test-Path -LiteralPath $docsDir -PathType Container) {
    Get-ChildItem -LiteralPath $docsDir -Filter '*.md' -Recurse -File |
        Sort-Object FullName |
        ForEach-Object { $markdownFiles.Add($_.FullName) }
}

$linkRegex = [regex]'!?\[[^\]]*\]\(([^)\s]+)(?:\s+"[^"]*")?\)'
$brokenLinks = [Collections.Generic.List[string]]::new()

foreach ($file in $markdownFiles) {
    $content = Get-Content -LiteralPath $file -Raw
    $dir = Split-Path -Parent $file
    $relativeFile = $file.Substring($workspace.Length).TrimStart('\', '/')

    foreach ($match in $linkRegex.Matches($content)) {
        $rawTarget = $match.Groups[1].Value
        if ($rawTarget -match '^(https?|mailto):' -or $rawTarget.StartsWith('#')) {
            continue
        }
        $targetNoFragment = ($rawTarget -split '#')[0]
        if ([string]::IsNullOrWhiteSpace($targetNoFragment)) {
            continue
        }
        $targetPath = [IO.Path]::GetFullPath((Join-Path $dir $targetNoFragment))
        if (-not (Test-Path -LiteralPath $targetPath)) {
            $brokenLinks.Add("${relativeFile}: broken link -> $rawTarget")
        }
    }
}

if ($brokenLinks.Count -gt 0) {
    $brokenLinks | ForEach-Object { Write-Error $_ }
    throw "Documentation link check failed with $($brokenLinks.Count) broken link(s)"
}

# Verify version consistency across mod metadata, build script, READMEs, and CHANGELOG.
$modSource = Get-Content -LiteralPath (Join-Path $workspace 'mods\adaptive-taskbar-morph.wh.cpp') -Raw
$versionMatch = [regex]::Match($modSource, '(?m)^// @version\s+([0-9]+\.[0-9]+\.[0-9]+)\r?$')
if (-not $versionMatch.Success) {
    throw 'Could not extract @version from mods/adaptive-taskbar-morph.wh.cpp'
}
$expectedVersion = $versionMatch.Groups[1].Value

$checks = @(
    @{
        Path = 'tools\build-adaptive.ps1'
        Pattern = "WH_MOD_VERSION=L\\`"$expectedVersion\\`""
        Label = 'build-adaptive.ps1 WH_MOD_VERSION'
    },
    @{
        Path = 'README.md'
        Pattern = "version-$([regex]::Escape($expectedVersion))-"
        Label = 'README.md version badge'
    },
    @{
        Path = 'README.ru.md'
        Pattern = "$([regex]::Escape($expectedVersion))-"
        Label = 'README.ru.md version badge'
    },
    @{
        Path = 'CHANGELOG.md'
        Pattern = "(?m)^##\s+$([regex]::Escape($expectedVersion))\b"
        Label = 'CHANGELOG.md version heading'
    }
)

foreach ($check in $checks) {
    $text = Get-Content -LiteralPath (Join-Path $workspace $check.Path) -Raw
    if ($text -notmatch $check.Pattern) {
        throw "Version mismatch ($expectedVersion): $($check.Label) in $($check.Path)"
    }
}

Write-Output "Docs links passed for $($markdownFiles.Count) markdown file(s); version=$expectedVersion"
