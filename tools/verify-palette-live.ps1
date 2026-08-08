param([string]$OutputPath)

$ErrorActionPreference = 'Stop'
$workspace = Split-Path -Parent $PSScriptRoot
if (-not $OutputPath) {
    $OutputPath = Join-Path $workspace '.local\palette-live-verification.txt'
}

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole(
        [Security.Principal.WindowsBuiltInRole]::Administrator)) {
    $nativePowerShell = "$env:windir\System32\WindowsPowerShell\v1.0\powershell.exe"
    $process = Start-Process -FilePath $nativePowerShell -Verb RunAs `
        -WindowStyle Hidden -PassThru -Wait -ArgumentList @(
            '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File',
            "`"$PSCommandPath`"", '-OutputPath', "`"$OutputPath`"")
    if (Test-Path -LiteralPath $OutputPath) {
        Get-Content -LiteralPath $OutputPath
    }
    exit $process.ExitCode
}

trap {
    $directory = Split-Path -Parent $OutputPath
    New-Item -ItemType Directory -Path $directory -Force | Out-Null
    ($_ | Out-String) | Set-Content -LiteralPath $OutputPath -Encoding UTF8
    exit 1
}

function Get-Sha256([string]$Path) {
    $stream = [IO.File]::OpenRead($Path)
    try {
        $sha = [Security.Cryptography.SHA256]::Create()
        try { return ([BitConverter]::ToString($sha.ComputeHash($stream))).Replace('-', '') }
        finally { $sha.Dispose() }
    } finally { $stream.Dispose() }
}

$modsKey = 'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine\Mods'
$palette = Get-ItemProperty -LiteralPath "$modsKey\local@adaptive-taskbar-palette"
$morph = Get-ItemProperty -LiteralPath "$modsKey\local@adaptive-taskbar-morph"
$styler = Get-ItemProperty -LiteralPath "$modsKey\windows-11-taskbar-styler"
if ($palette.Disabled -ne 0) { throw 'Palette is disabled' }
if ($morph.Disabled -eq 0) { throw 'Morph and Palette are enabled together' }
if ($styler.Disabled -ne 0) { throw 'Taskbar Styler is disabled' }

$modules = Get-Process -Name explorer -Module
$paletteModule = $modules | Where-Object {
    $_.ModuleName -like 'local@adaptive-taskbar-palette*'
} | Select-Object -First 1
$morphModule = $modules | Where-Object {
    $_.ModuleName -like 'local@adaptive-taskbar-morph*'
} | Select-Object -First 1
$stylerModule = $modules | Where-Object {
    $_.ModuleName -like 'windows-11-taskbar-styler*'
} | Select-Object -First 1
if (-not $paletteModule) { throw 'Explorer has not loaded Palette' }
if ($morphModule) { throw "Explorer still loaded Morph: $($morphModule.ModuleName)" }
if (-not $stylerModule) { throw 'Explorer has not loaded Taskbar Styler' }
if ($paletteModule.ModuleName -ne $palette.LibraryFileName) {
    throw 'Loaded Palette DLL does not match registry'
}

$built = Join-Path $workspace '.adaptive-taskbar-palette-build-test.dll'
$builtHash = Get-Sha256 $built
$loadedHash = Get-Sha256 $paletteModule.FileName
if ($builtHash -ne $loadedHash) { throw 'Loaded Palette DLL hash mismatch' }

$result = @(
    "Loaded=$($paletteModule.ModuleName)",
    "Path=$($paletteModule.FileName)",
    "Version=$($palette.Version)",
    "SHA256=$loadedHash",
    "Styler=$($stylerModule.ModuleName)",
    'MorphLoaded=false'
)
$directory = Split-Path -Parent $OutputPath
New-Item -ItemType Directory -Path $directory -Force | Out-Null
$result | Set-Content -LiteralPath $OutputPath -Encoding UTF8
$result
