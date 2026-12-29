$ErrorActionPreference = 'Stop'

$workspace = Split-Path -Parent $PSScriptRoot
$compiler = 'C:\Program Files\Windhawk\Compiler\bin\clang++.exe'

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

foreach ($file in $testFiles) {
    $source = $file.FullName
    $exeName = ".$($file.BaseName).exe"
    $output = Join-Path $workspace $exeName

    Write-Host "Compiling $($file.Name)..."
    & $compiler '-std=c++23' '-Wall' '-Wextra' '-Werror' '-static' $source '-o' $output
    if ($LASTEXITCODE -ne 0) {
        throw "Test compilation failed for $($file.Name) with exit code $LASTEXITCODE"
    }

    Write-Host "Running $($file.Name)..."
    & $output
    if ($LASTEXITCODE -ne 0) {
        throw "Test execution failed for $($file.Name) with exit code $LASTEXITCODE"
    }
}

Write-Host "All logic tests passed successfully."
