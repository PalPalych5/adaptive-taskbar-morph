<#
.SYNOPSIS
    Compiles and executes the Slice 5 scene-aware capture sources C++ test.
.DESCRIPTION
    Thin compiler/runner that verifies the pure geometry and seam contracts for Slice 5
    by compiling tests/adaptive-taskbar-morph-capture-sources-tests.cpp against
    mods/adaptive-taskbar-morph.wh.cpp with clang++ under -std=c++23 -Wall -Wextra -Werror -static.
#>

$ErrorActionPreference = 'Stop'

$workspace = Split-Path -Parent $PSScriptRoot
$compiler = 'C:\Program Files\Windhawk\Compiler\bin\clang++.exe'
$testFile = Join-Path $workspace 'tests\adaptive-taskbar-morph-capture-sources-tests.cpp'
$output = Join-Path $workspace '.adaptive-taskbar-morph-capture-sources-tests.exe'

if (-not (Test-Path -LiteralPath $testFile -PathType Leaf)) {
    throw "Test file not found: $testFile"
}

Write-Host "Compiling adaptive-taskbar-morph-capture-sources-tests.cpp..."
& $compiler '-std=c++23' '-Wall' '-Wextra' '-Werror' '-static' $testFile '-o' $output
if ($LASTEXITCODE -ne 0) {
    throw "Test compilation failed for adaptive-taskbar-morph-capture-sources-tests.cpp with exit code $LASTEXITCODE"
}

try {
    Write-Host "Running adaptive-taskbar-morph-capture-sources-tests.cpp..."
    & $output
    if ($LASTEXITCODE -ne 0) {
        throw "Test execution failed for adaptive-taskbar-morph-capture-sources-tests.cpp with exit code $LASTEXITCODE"
    }
}
finally {
    if (Test-Path -LiteralPath $output) {
        Remove-Item -LiteralPath $output -Force -ErrorAction SilentlyContinue
    }
}

Write-Host "Capture sources tests passed successfully."
