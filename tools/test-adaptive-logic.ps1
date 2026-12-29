param(
    [string]$WindhawkRoot = $(if ($env:WINDHAWK_ROOT) { $env:WINDHAWK_ROOT } else { 'C:\Program Files\Windhawk' })
)

$ErrorActionPreference = 'Stop'

$workspace = Split-Path -Parent $PSScriptRoot
$compiler = Join-Path $WindhawkRoot 'Compiler\bin\clang++.exe'
if (-not (Test-Path -LiteralPath $compiler -PathType Leaf)) {
    $compiler = (Get-Command clang++ -ErrorAction Stop).Source
}
$modSource = Join-Path $workspace 'mods\adaptive-taskbar-morph.wh.cpp'
$marker = '// === Runtime implementation ==='

$testFiles = Get-ChildItem -Path (Join-Path $workspace 'tests') -Filter 'adaptive-taskbar-morph-*-tests.cpp' | Sort-Object Name

$installer = Get-Content -LiteralPath `
    (Join-Path $PSScriptRoot 'install-adaptive-local.ps1') -Raw
if ($installer -notmatch `
        "topLineOverrides\.desktop'\s+String\s+'none'") {
    throw 'Local installer must keep the no-window Desktop top line disabled'
}

if ($testFiles.Count -eq 0) {
    throw "No test files matching adaptive-taskbar-morph-*-tests.cpp found in tests directory."
}

$pureHeaderDir = Join-Path $env:TEMP ("atm-pure-logic-" + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Force -Path $pureHeaderDir | Out-Null
$pureHeaderPath = Join-Path $pureHeaderDir 'adaptive_taskbar_morph_pure.hpp'

try {
    $allLines = [IO.File]::ReadAllLines($modSource)
    $markerIndex = [Array]::IndexOf($allLines, $marker)
    if ($markerIndex -lt 0) {
        throw "Pure/runtime separator marker not found in $modSource"
    }
    [IO.File]::WriteAllLines($pureHeaderPath, $allLines[0..($markerIndex - 1)], [Text.UTF8Encoding]::new($false))

    foreach ($file in $testFiles) {
        $source = $file.FullName
        $exeName = ".$($file.BaseName).exe"
        $output = Join-Path $workspace $exeName

        Write-Host "Compiling $($file.Name)..."
        & $compiler '-std=c++23' '-Wall' '-Wextra' '-Werror' '-static' "-I$pureHeaderDir" $source '-o' $output
        if ($LASTEXITCODE -ne 0) {
            throw "Test compilation failed for $($file.Name) with exit code $LASTEXITCODE"
        }

        Write-Host "Running $($file.Name)..."
        & $output
        if ($LASTEXITCODE -ne 0) {
            throw "Test execution failed for $($file.Name) with exit code $LASTEXITCODE"
        }
    }
}
finally {
    if (Test-Path -LiteralPath $pureHeaderDir) {
        Remove-Item -LiteralPath $pureHeaderDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}

Write-Host "All logic tests passed successfully."
