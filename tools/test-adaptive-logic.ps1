$ErrorActionPreference = 'Stop'

$workspace = Split-Path -Parent $PSScriptRoot
$compiler = 'C:\Program Files\Windhawk\Compiler\bin\clang++.exe'
$source =
    Join-Path $workspace 'tests\adaptive-taskbar-morph-logic-tests.cpp'
$output =
    Join-Path $workspace '.adaptive-taskbar-morph-logic-tests.exe'

& $compiler '-std=c++23' '-Wall' '-Wextra' '-Werror' '-static' `
    $source '-o' $output
if ($LASTEXITCODE -ne 0) {
    throw "Logic test compilation failed with exit code $LASTEXITCODE"
}

& $output
if ($LASTEXITCODE -ne 0) {
    throw "Logic tests failed with exit code $LASTEXITCODE"
}

