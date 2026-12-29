param(
    [string]$WindhawkRoot = $(if ($env:WINDHAWK_ROOT) { $env:WINDHAWK_ROOT } else { 'C:\Program Files\Windhawk' })
)

$ErrorActionPreference = 'Stop'

if ($PSVersionTable.PSVersion.Major -ge 7) {
    $PSNativeCommandArgumentPassing = 'Legacy'
}

$workspace = Split-Path -Parent $PSScriptRoot
$compiler = Join-Path $WindhawkRoot 'Compiler\bin\clang++.exe'
$include = Join-Path $WindhawkRoot 'Compiler\include'
$engineRoot = Join-Path $WindhawkRoot 'Engine'
$windhawkLib = Get-ChildItem -LiteralPath $engineRoot -Directory -ErrorAction SilentlyContinue |
    Sort-Object {
        $v = $null
        if ([version]::TryParse(($_.Name -replace '-.*$', ''), [ref]$v)) { $v } else { [version]'0.0.0' }
    } -Descending |
    ForEach-Object { Join-Path $_.FullName '64\windhawk.lib' } |
    Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } |
    Select-Object -First 1
if (-not $windhawkLib) {
    throw "Could not locate windhawk.lib under $engineRoot\*\64\windhawk.lib"
}
$source =
    Join-Path $workspace 'mods\adaptive-taskbar-morph.wh.cpp'
$output =
    Join-Path $workspace '.adaptive-taskbar-morph-build-test.dll'

$commonArguments = @(
    '-x', 'c++',
    '-std=c++23',
    '-target', 'x86_64-w64-mingw32',
    '-DUNICODE',
    '-D_UNICODE',
    '-DWINVER=0x0A00',
    '-D_WIN32_WINNT=0x0A00',
    '-D_WIN32_IE=0x0A00',
    '-DNTDDI_VERSION=0x0A000008',
    '-D__USE_MINGW_ANSI_STDIO=0',
    '-DWH_MOD',
    '-DWH_MOD_ID=L\"adaptive-taskbar-morph\"',
    '-DWH_MOD_VERSION=L\"1.0.0\"',
    '-include', 'windhawk_api.h',
    "-I$include",
    '-Wall',
    '-Wextra',
    '-Wno-unused-parameter',
    '-Wno-missing-field-initializers',
    '-Wno-cast-function-type-mismatch'
)

& $compiler @commonArguments '-Werror' '-fsyntax-only' $source
if ($LASTEXITCODE -ne 0) {
    throw "Strict syntax check failed with exit code $LASTEXITCODE"
}

& $compiler @commonArguments '-O2' '-shared' '-Wl,--export-all-symbols' `
    '-Wl,--no-insert-timestamp' `
    '-o' $output '-x' 'none' $windhawkLib '-x' 'c++' $source `
    '-ldwmapi' '-lgdi32' '-lole32' '-loleaut32' '-lruntimeobject'
if ($LASTEXITCODE -ne 0) {
    throw "Production link failed with exit code $LASTEXITCODE"
}

Write-Output "Built Adaptive Taskbar Morph production DLL: $output"
