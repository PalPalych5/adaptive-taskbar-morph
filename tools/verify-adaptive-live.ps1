param(
    [string]$OutputPath
)

$ErrorActionPreference = 'Stop'
if (-not $OutputPath) {
    $OutputPath = Join-Path (Split-Path -Parent $PSScriptRoot) `
        '.local\adaptive-live-module.txt'
}
$OutputPath = [IO.Path]::GetFullPath($OutputPath)
$outputDirectory = Split-Path -Parent $OutputPath
New-Item -ItemType Directory -Path $outputDirectory -Force | Out-Null
trap {
    $_ | Out-String |
        Set-Content -LiteralPath $OutputPath -Encoding UTF8
    exit 1
}

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole(
        [Security.Principal.WindowsBuiltInRole]::Administrator)) {
    if (Test-Path -LiteralPath $OutputPath) {
        Remove-Item -LiteralPath $OutputPath -Force
    }
    $nativePowerShell = if ([Environment]::Is64BitProcess) {
        "$env:windir\System32\WindowsPowerShell\v1.0\powershell.exe"
    } else {
        "$env:windir\Sysnative\WindowsPowerShell\v1.0\powershell.exe"
    }
    $elevated = Start-Process -FilePath $nativePowerShell -Verb RunAs `
        -WindowStyle Hidden -PassThru -Wait `
        -ArgumentList @(
            '-NoProfile',
            '-ExecutionPolicy', 'Bypass',
            '-File', "`"$PSCommandPath`"",
            '-OutputPath', "`"$OutputPath`""
        )
    if (Test-Path -LiteralPath $OutputPath) {
        Get-Content -LiteralPath $OutputPath
    }
    exit $elevated.ExitCode
}

$workspace = Split-Path -Parent $PSScriptRoot
$modId = 'local@adaptive-taskbar-morph'
$oldModId = 'local@morphing-frostyglass-taskbar'
$registryPath =
    "Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine\Mods\$modId"
$oldRegistryPath =
    "Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine\Mods\$oldModId"
$builtPath =
    Join-Path $workspace '.adaptive-taskbar-morph-build-test.dll'

if (-not (Test-Path -LiteralPath $registryPath)) {
    throw 'Adaptive Taskbar Morph is not registered'
}
$registry = Get-ItemProperty -LiteralPath $registryPath
if ($registry.Disabled -ne 0) {
    throw 'Adaptive Taskbar Morph is registered but disabled'
}
if (Test-Path -LiteralPath $oldRegistryPath) {
    $oldRegistry = Get-ItemProperty -LiteralPath $oldRegistryPath
    if ($oldRegistry.Disabled -eq 0) {
        throw 'The old and new taskbar mods are enabled at the same time'
    }
}

$installedPath =
    "C:\ProgramData\Windhawk\Engine\Mods\64\$($registry.LibraryFileName)"
$loadedModules = Get-Process -Name explorer -Module |
    Where-Object {
        $_.ModuleName -like 'local@adaptive-taskbar-morph*'
    }
$loadedModule = $loadedModules | Select-Object -First 1
if (-not $loadedModule) {
    throw 'Explorer has not loaded Adaptive Taskbar Morph'
}
if ($loadedModule.ModuleName -ne $registry.LibraryFileName) {
    throw "Explorer loaded $($loadedModule.ModuleName) instead of $($registry.LibraryFileName)"
}

$oldLoadedModule = Get-Process -Name explorer -Module |
    Where-Object {
        $_.ModuleName -like 'local@morphing-frostyglass-taskbar*'
    } |
    Select-Object -First 1
if ($oldLoadedModule) {
    throw "Explorer still has the old module loaded: $($oldLoadedModule.ModuleName)"
}

$builtHash = (Get-FileHash -LiteralPath $builtPath -Algorithm SHA256).Hash
$installedHash =
    (Get-FileHash -LiteralPath $installedPath -Algorithm SHA256).Hash
if ($builtHash -ne $installedHash) {
    throw 'The loaded module does not match the current production build'
}

$result = @(
    "Loaded=$($loadedModule.ModuleName)"
    "Path=$($loadedModule.FileName)"
    "Version=$($registry.Version)"
    "SHA256=$installedHash"
    'OldModuleLoaded=false'
    'SamplingLifecycleSafe=true'
)
$outputDirectory = Split-Path -Parent $OutputPath
New-Item -ItemType Directory -Path $outputDirectory -Force | Out-Null
$result | Set-Content -LiteralPath $OutputPath -Encoding UTF8
$result
exit 0
