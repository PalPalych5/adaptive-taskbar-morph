param(
    [Parameter(Mandatory)]
    [ValidateSet('AfterBackup', 'AfterDesktop', 'DuringCapture')]
    [string]$FaultStage
)

$ErrorActionPreference = 'Stop'

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole(
        [Security.Principal.WindowsBuiltInRole]::Administrator)) {
    $nativePowerShell =
        "$env:windir\System32\WindowsPowerShell\v1.0\powershell.exe"
    $arguments = @(
        '-NoProfile',
        '-ExecutionPolicy', 'Bypass',
        '-File', "`"$PSCommandPath`"",
        '-FaultStage', $FaultStage
    )
    $elevated = Start-Process -FilePath $nativePowerShell -Verb RunAs `
        -WindowStyle Hidden -PassThru -Wait -ArgumentList $arguments
    exit $elevated.ExitCode
}

. (Join-Path $PSScriptRoot 'showcase-capture-support.ps1')
. (Join-Path $PSScriptRoot 'showcase-clean-environment.ps1')
. (Join-Path $PSScriptRoot 'always-preset-capture-support.ps1')

$workspace = Split-Path -Parent $PSScriptRoot
$registryPath =
    'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine\Mods' +
    '\local@adaptive-taskbar-morph'
$settingsPath = "$registryPath\Settings"
$settingNames = @(
    'preset',
    'scenes.desktop',
    'scenes.windowed',
    'scenes.maximized',
    'fullBarAppearance.colorMode',
    'fullBarAppearance.adaptiveStrength',
    'advanced.debugLogging'
)

function Get-SettingsSignature {
    $settings = Get-ItemProperty -LiteralPath $settingsPath
    return (
        @(
            foreach ($name in $settingNames) {
                "$name=$($settings.$name)"
            }
        ) -join '|'
    )
}

function Get-CaptureHashes {
    $matrix = @(Get-AlwaysPresetCaptureMatrix -Workspace $workspace)
    return @(
        foreach ($preset in $matrix) {
            foreach ($scene in $preset.Scenes) {
                if (-not (
                    Test-Path -LiteralPath $scene.Path -PathType Leaf
                )) {
                    throw "Capture is missing before fault test: " +
                        $scene.Path
                }
                "$($scene.Path)=$((Get-FileHash `
                    -LiteralPath $scene.Path -Algorithm SHA256).Hash)"
            }
        }
    ) -join '|'
}

function Get-StateSignature([object]$State) {
    if (-not $State.ValueExists) {
        return 'missing'
    }
    return "$($State.Kind):$($State.Value)"
}

$advancedRegistryPath =
    'Registry::HKEY_CURRENT_USER\Software\Microsoft\Windows' +
    '\CurrentVersion\Explorer\Advanced'
$clockRegistryPath =
    'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine\Mods' +
    '\taskbar-clock-customization'
$settingsBefore = Get-SettingsSignature
$capturesBefore = Get-CaptureHashes
$animationBefore = Get-ShowcaseSystemAnimationEnabled
$filterBefore = Get-StateSignature (
    Get-ShowcaseRegistryValueState `
        -Path $advancedRegistryPath `
        -Name 'VirtualDesktopTaskbarFilter'
)
$clockBefore = Get-StateSignature (
    Get-ShowcaseRegistryValueState `
        -Path $clockRegistryPath `
        -Name 'Disabled'
)
$startedAt = Get-Date

$nativePowerShell =
    "$env:windir\System32\WindowsPowerShell\v1.0\powershell.exe"
$captureScript =
    Join-Path $PSScriptRoot 'capture-always-preset-scenes.ps1'
$arguments = @(
    '-NoProfile',
    '-ExecutionPolicy', 'Bypass',
    '-File', "`"$captureScript`"",
    '-FaultStage', $FaultStage
)
$capture = Start-Process -FilePath $nativePowerShell `
    -WindowStyle Hidden -PassThru -Wait -ArgumentList $arguments
if ($capture.ExitCode -eq 0) {
    throw "Injected fault '$FaultStage' unexpectedly succeeded"
}

if ((Get-SettingsSignature) -ne $settingsBefore) {
    throw "Windhawk settings changed after fault '$FaultStage'"
}
if ((Get-CaptureHashes) -ne $capturesBefore) {
    throw "Published captures changed after fault '$FaultStage'"
}
if ((Get-ShowcaseSystemAnimationEnabled) -ne $animationBefore) {
    throw "System animation changed after fault '$FaultStage'"
}
$filterAfter = Get-StateSignature (
    Get-ShowcaseRegistryValueState `
        -Path $advancedRegistryPath `
        -Name 'VirtualDesktopTaskbarFilter'
)
if ($filterAfter -ne $filterBefore) {
    throw "Virtual desktop filter changed after fault '$FaultStage'"
}
$clockAfter = Get-StateSignature (
    Get-ShowcaseRegistryValueState `
        -Path $clockRegistryPath `
        -Name 'Disabled'
)
if ($clockAfter -ne $clockBefore) {
    throw "Clock mod state changed after fault '$FaultStage'"
}

$backupRoot = Get-ChildItem -LiteralPath (
        Join-Path $workspace '.local\showcase-backups'
    ) -Directory |
    Where-Object { $_.LastWriteTime -ge $startedAt.AddSeconds(-2) } |
    Sort-Object LastWriteTime -Descending |
    Select-Object -First 1
if (-not $backupRoot) {
    throw "Fault '$FaultStage' did not create a backup"
}
$taskbandBefore = Join-Path $backupRoot.FullName 'taskband.reg'
$taskbandAfter = Join-Path $backupRoot.FullName 'taskband-restored.reg'
if (-not (Test-Path -LiteralPath $taskbandAfter -PathType Leaf)) {
    throw "Fault '$FaultStage' did not verify Taskband restoration"
}
if (
    (Get-FileHash -LiteralPath $taskbandBefore -Algorithm SHA256).Hash -ne
    (Get-FileHash -LiteralPath $taskbandAfter -Algorithm SHA256).Hash
) {
    throw "Taskband differs after fault '$FaultStage'"
}
$pinnedDirectory = Join-Path $env:APPDATA `
    'Microsoft\Internet Explorer\Quick Launch\User Pinned\TaskBar'
$pinnedManifest = Get-Content -LiteralPath (
        Join-Path $backupRoot.FullName 'pinned-manifest.json'
    ) -Raw | ConvertFrom-Json
if (-not (
    Test-ShowcaseDirectoryManifest `
        -Path $pinnedDirectory `
        -Manifest $pinnedManifest
)) {
    throw "Pinned shortcuts differ after fault '$FaultStage'"
}

Write-Output (
    "always preset fault restoration passed: stage=$FaultStage " +
    "captureExit=$($capture.ExitCode) backup=$($backupRoot.FullName)"
)
