param(
    [switch]$Activate,
    [switch]$DebugLogging
)

$ErrorActionPreference = 'Stop'

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole(
        [Security.Principal.WindowsBuiltInRole]::Administrator)) {
    $nativePowerShell = if ([Environment]::Is64BitProcess) {
        "$env:windir\System32\WindowsPowerShell\v1.0\powershell.exe"
    } else {
        "$env:windir\Sysnative\WindowsPowerShell\v1.0\powershell.exe"
    }
    $arguments = @(
        '-NoProfile',
        '-ExecutionPolicy', 'Bypass',
        '-File', "`"$PSCommandPath`""
    )
    if ($Activate) {
        $arguments += '-Activate'
    }
    if ($DebugLogging) {
        $arguments += '-DebugLogging'
    }
    $elevated = Start-Process -FilePath $nativePowerShell -Verb RunAs `
        -WindowStyle Hidden -PassThru -Wait -ArgumentList $arguments
    exit $elevated.ExitCode
}

$workspace = Split-Path -Parent $PSScriptRoot
$modId = 'local@adaptive-taskbar-morph'
$oldModId = 'local@morphing-frostyglass-taskbar'
$engineRoot = 'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine'
$registryPath = "$engineRoot\Mods\$modId"
$oldRegistryPath = "$engineRoot\Mods\$oldModId"
$writablePath = "$engineRoot\ModsWritable\$modId"
$engineMods = 'C:\ProgramData\Windhawk\Engine\Mods\64'
$modsSource = 'C:\ProgramData\Windhawk\ModsSource'
$builtDll =
    Join-Path $workspace '.adaptive-taskbar-morph-build-test.dll'
$source =
    Join-Path $workspace 'mods\adaptive-taskbar-morph.wh.cpp'

if (-not (Test-Path -LiteralPath $builtDll -PathType Leaf)) {
    throw 'Production DLL is missing; run tools\build-adaptive.ps1 first'
}

$builtHash = (Get-FileHash -LiteralPath $builtDll -Algorithm SHA256).Hash
$buildTagValue =
    [Convert]::ToUInt32($builtHash.Substring(0, 8), 16) % 1000000
$buildTag = '{0:D6}' -f $buildTagValue
$dllName = "local@adaptive-taskbar-morph_1.0.0_$buildTag.dll"
$installedDll = Join-Path $engineMods $dllName

if (-not (Test-Path -LiteralPath $installedDll)) {
    Copy-Item -LiteralPath $builtDll -Destination $installedDll
} else {
    $installedHash =
        (Get-FileHash -LiteralPath $installedDll -Algorithm SHA256).Hash
    if ($installedHash -ne $builtHash) {
        throw "Build tag collision for $dllName"
    }
}

Copy-Item -LiteralPath $source `
    -Destination (Join-Path $modsSource "$modId.wh.cpp") -Force
New-Item -Path $registryPath -Force | Out-Null
New-Item -Path "$registryPath\Settings" -Force | Out-Null
New-Item -Path $writablePath -Force | Out-Null

function Set-RegistryValue(
    [string]$Path,
    [string]$Name,
    [Microsoft.Win32.RegistryValueKind]$Type,
    [object]$Value
) {
    New-ItemProperty -LiteralPath $Path -Name $Name `
        -PropertyType $Type -Value $Value -Force | Out-Null
}

Set-RegistryValue $registryPath 'LibraryFileName' String $dllName
Set-RegistryValue $registryPath 'Version' String '1.0.0'
Set-RegistryValue $registryPath 'Include' String 'explorer.exe'
Set-RegistryValue $registryPath 'Exclude' String ''
Set-RegistryValue $registryPath 'Architecture' String 'x86-64'
Set-RegistryValue $registryPath 'LoggingEnabled' DWord 1
Set-RegistryValue $registryPath 'Disabled' DWord ([int](-not $Activate))

$settingsPath = "$registryPath\Settings"
Set-RegistryValue $settingsPath 'preset' String 'adaptiveMorph'
Set-RegistryValue $settingsPath 'scenes.desktop' String 'usePreset'
Set-RegistryValue $settingsPath 'scenes.windowed' String 'usePreset'
Set-RegistryValue $settingsPath 'scenes.maximized' String 'usePreset'
Set-RegistryValue $settingsPath 'adaptiveProfile' String 'balanced'
Set-RegistryValue $settingsPath 'topLine' String 'neutral'
Set-RegistryValue $settingsPath 'animationPolicy' String 'followWindows'
Set-RegistryValue $settingsPath 'capsuleAppearance.tintColor' String '#303238'
Set-RegistryValue $settingsPath 'capsuleAppearance.tintOpacity' DWord 18
Set-RegistryValue $settingsPath 'capsuleAppearance.blurAmount' DWord 20
Set-RegistryValue $settingsPath 'capsuleAppearance.cornerRadius' DWord 10
Set-RegistryValue $settingsPath 'capsuleAppearance.topInset' DWord 0
Set-RegistryValue $settingsPath 'capsuleAppearance.bottomInset' DWord 4
Set-RegistryValue $settingsPath 'fullBarAppearance.colorMode' String 'adaptive'
Set-RegistryValue $settingsPath 'fullBarAppearance.staticColor' String '#101218'
Set-RegistryValue $settingsPath 'fullBarAppearance.fallbackColor' String '#101218'
Set-RegistryValue $settingsPath 'fullBarAppearance.cornerRadius' DWord 0
Set-RegistryValue $settingsPath 'fullBarAppearance.topInset' DWord 0
Set-RegistryValue $settingsPath 'fullBarAppearance.bottomInset' DWord 0
Set-RegistryValue $settingsPath 'topLineOverrides.desktop' String 'useGlobal'
Set-RegistryValue $settingsPath 'topLineOverrides.windowed' String 'useGlobal'
Set-RegistryValue $settingsPath 'topLineOverrides.maximized' String 'useGlobal'
Set-RegistryValue $settingsPath 'behavior.animationDurationMs' DWord 260
Set-RegistryValue $settingsPath 'behavior.captureGracePeriodMs' DWord 3000
Set-RegistryValue $settingsPath 'behavior.fullscreen' String 'ignore'
Set-RegistryValue $settingsPath 'behavior.excludedPrograms[0]' String ''
Set-RegistryValue $settingsPath 'advanced.foregroundOverride' String 'automatic'
Set-RegistryValue $settingsPath 'advanced.debugLogging' DWord `
    ([int][bool]$DebugLogging)

$settingsChangeTime = [int][DateTimeOffset]::UtcNow.ToUnixTimeSeconds()
Set-RegistryValue $registryPath 'SettingsChangeTime' DWord $settingsChangeTime

if ($Activate) {
    $localDirectory = Join-Path $workspace '.local'
    New-Item -ItemType Directory -Path $localDirectory -Force | Out-Null
    if (Test-Path -LiteralPath $oldRegistryPath) {
        $oldDisabled =
            (Get-ItemProperty -LiteralPath $oldRegistryPath).Disabled
        Set-Content -LiteralPath `
            (Join-Path $localDirectory 'old-mod-disabled-before-adaptive.txt') `
            -Value $oldDisabled -Encoding ASCII
        Set-RegistryValue $oldRegistryPath 'Disabled' DWord 1
    }

    Get-Process -Name explorer -ErrorAction SilentlyContinue |
        Stop-Process -Force
    Start-Process -FilePath "$env:WINDIR\explorer.exe" -WindowStyle Hidden
}

Write-Output "Installed=$dllName"
Write-Output "SHA256=$builtHash"
Write-Output "Activated=$([bool]$Activate)"
Write-Output "OldModChanged=$([bool]($Activate -and (Test-Path -LiteralPath $oldRegistryPath)))"

