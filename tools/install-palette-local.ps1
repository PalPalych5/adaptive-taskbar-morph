param(
    [switch]$Activate,
    [ValidateSet('translucent-taskbar-adaptive', 'dock-like-adaptive',
                 'frosty-glass-adaptive')]
    [string]$Adapter = 'frosty-glass-adaptive',
    [switch]$DebugLogging
)

$ErrorActionPreference = 'Stop'

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole(
        [Security.Principal.WindowsBuiltInRole]::Administrator)) {
    $nativePowerShell = "$env:windir\System32\WindowsPowerShell\v1.0\powershell.exe"
    $arguments = @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-File',
                   "`"$PSCommandPath`"", '-Adapter', $Adapter)
    if ($Activate) { $arguments += '-Activate' }
    if ($DebugLogging) { $arguments += '-DebugLogging' }
    $process = Start-Process -FilePath $nativePowerShell -Verb RunAs `
        -WindowStyle Hidden -PassThru -Wait -ArgumentList $arguments
    if ($process.ExitCode -ne 0) {
        $latestPath = Join-Path (Split-Path -Parent $PSScriptRoot) `
            '.local\palette-live-backup\latest.txt'
        if (Test-Path -LiteralPath $latestPath) {
            $latestDirectory = (Get-Content -LiteralPath $latestPath -Raw).Trim()
            $failurePath = Join-Path $latestDirectory 'failure.log'
            if (Test-Path -LiteralPath $failurePath) {
                Write-Error (Get-Content -LiteralPath $failurePath -Raw)
            }
        }
    }
    exit $process.ExitCode
}

$workspace = Split-Path -Parent $PSScriptRoot
$modId = 'local@adaptive-taskbar-palette'
$morphId = 'local@adaptive-taskbar-morph'
$stylerId = 'windows-11-taskbar-styler'
$engineRoot = 'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Windhawk\Engine'
$paletteKey = "$engineRoot\Mods\$modId"
$morphKey = "$engineRoot\Mods\$morphId"
$stylerKey = "$engineRoot\Mods\$stylerId"
$paletteWritableKey = "$engineRoot\ModsWritable\$modId"
$engineMods = 'C:\ProgramData\Windhawk\Engine\Mods\64'
$modsSource = 'C:\ProgramData\Windhawk\ModsSource'
$builtDll = Join-Path $workspace '.adaptive-taskbar-palette-build-test.dll'
$source = Join-Path $workspace 'mods\adaptive-taskbar-palette.wh.cpp'
$adapterPath = Join-Path $workspace "styler-configs\$Adapter.yaml"

foreach ($required in @($builtDll, $source, $adapterPath)) {
    if (-not (Test-Path -LiteralPath $required -PathType Leaf)) {
        throw "Required file is missing: $required"
    }
}
if (-not (Test-Path -LiteralPath $stylerKey)) {
    throw 'Windows 11 Taskbar Styler is not installed'
}

function Get-Sha256([string]$Path) {
    $stream = [IO.File]::OpenRead($Path)
    try {
        $sha = [Security.Cryptography.SHA256]::Create()
        try {
            return ([BitConverter]::ToString($sha.ComputeHash($stream))).Replace('-', '')
        } finally { $sha.Dispose() }
    } finally { $stream.Dispose() }
}

function Set-RegistryValue([string]$Path, [string]$Name,
                           [Microsoft.Win32.RegistryValueKind]$Type,
                           [object]$Value) {
    if (-not (Test-Path -LiteralPath $Path)) {
        New-Item -Path $Path -Force | Out-Null
    }
    New-ItemProperty -LiteralPath $Path -Name $Name -PropertyType $Type `
        -Value $Value -Force | Out-Null
}

$backupRoot = Join-Path $workspace '.local\palette-live-backup'
New-Item -ItemType Directory -Path $backupRoot -Force | Out-Null
$backupDirectory = Join-Path $backupRoot ([DateTime]::UtcNow.ToString('yyyyMMdd-HHmmss'))
New-Item -ItemType Directory -Path $backupDirectory -Force | Out-Null
$nativeReg = "$env:windir\System32\reg.exe"
$backupEntries = @(
    @{ Name = 'palette'; Path = $paletteKey;
       NativePath = "HKLM\SOFTWARE\Windhawk\Engine\Mods\$modId" },
    @{ Name = 'paletteWritable'; Path = $paletteWritableKey;
       NativePath = "HKLM\SOFTWARE\Windhawk\Engine\ModsWritable\$modId" },
    @{ Name = 'morph'; Path = $morphKey;
       NativePath = "HKLM\SOFTWARE\Windhawk\Engine\Mods\$morphId" },
    @{ Name = 'styler'; Path = $stylerKey;
       NativePath = "HKLM\SOFTWARE\Windhawk\Engine\Mods\$stylerId" }
)
$manifest = @{}
foreach ($entry in $backupEntries) {
    $exists = Test-Path -LiteralPath $entry.Path
    $manifest[$entry.Name] = $exists
    if ($exists) {
        & $nativeReg export $entry.NativePath `
            (Join-Path $backupDirectory "$($entry.Name).reg") /y | Out-Null
        if ($LASTEXITCODE -ne 0) {
            throw "Failed to back up $($entry.NativePath)"
        }
    }
}
$manifest | ConvertTo-Json | Set-Content `
    -LiteralPath (Join-Path $backupDirectory 'manifest.json') -Encoding UTF8
Set-Content -LiteralPath (Join-Path $backupRoot 'latest.txt') `
    -Value $backupDirectory -Encoding UTF8
$baselinePath = Join-Path $backupRoot 'baseline.txt'
if (-not $manifest.palette -and
    -not (Test-Path -LiteralPath $baselinePath)) {
    Set-Content -LiteralPath $baselinePath -Value $backupDirectory -Encoding UTF8
}

function Restore-Backup {
    foreach ($entry in $backupEntries) {
        if (Test-Path -LiteralPath $entry.Path) {
            Remove-Item -LiteralPath $entry.Path -Recurse -Force
        }
        if ($manifest[$entry.Name]) {
            & $nativeReg import (Join-Path $backupDirectory "$($entry.Name).reg") |
                Out-Null
        }
    }
}

try {
    $builtHash = Get-Sha256 $builtDll
    $tag = '{0:D6}' -f ([Convert]::ToUInt32($builtHash.Substring(0, 8), 16) % 1000000)
    $dllName = "${modId}_1.0.0_$tag.dll"
    $installedDll = Join-Path $engineMods $dllName
    if (Test-Path -LiteralPath $installedDll) {
        if ((Get-Sha256 $installedDll) -ne $builtHash) {
            throw "Build tag collision: $dllName"
        }
    } else {
        Copy-Item -LiteralPath $builtDll -Destination $installedDll
    }
    Copy-Item -LiteralPath $source `
        -Destination (Join-Path $modsSource "$modId.wh.cpp") -Force

    New-Item -Path $paletteKey -Force | Out-Null
    New-Item -Path "$paletteKey\Settings" -Force | Out-Null
    New-Item -Path $paletteWritableKey -Force | Out-Null
    $paletteSettings = "$paletteKey\Settings"
    Set-RegistryValue $paletteKey 'LibraryFileName' String $dllName
    Set-RegistryValue $paletteKey 'Version' String '1.0.0'
    Set-RegistryValue $paletteKey 'Include' String 'explorer.exe'
    Set-RegistryValue $paletteKey 'Exclude' String ''
    Set-RegistryValue $paletteKey 'Architecture' String 'x86-64'
    Set-RegistryValue $paletteKey 'LoggingEnabled' DWord 1
    Set-RegistryValue $paletteKey 'Disabled' DWord ([int](-not $Activate))
    foreach ($scene in @('desktop', 'windowed', 'maximized')) {
        Set-RegistryValue $paletteSettings "scenes.$scene" String 'adaptive'
        Set-RegistryValue $paletteSettings "scenes.${scene}FixedColor" String '#101218'
    }
    Set-RegistryValue $paletteSettings 'palette.fallbackColor' String '#101218'
    Set-RegistryValue $paletteSettings 'palette.adaptiveStrength' DWord 65
    Set-RegistryValue $paletteSettings 'palette.contrastProtection' DWord 1
    Set-RegistryValue $paletteSettings 'behavior.enableAnimation' DWord 1
    Set-RegistryValue $paletteSettings 'behavior.animationDurationMs' DWord 260
    Set-RegistryValue $paletteSettings 'behavior.fullscreen' String 'ignore'
    Set-RegistryValue $paletteSettings 'behavior.excludedPrograms[0]' String ''
    Set-RegistryValue $paletteSettings 'advanced.debugLogging' DWord `
        ([int][bool]$DebugLogging)

    if ($Activate) {
        Set-RegistryValue $morphKey 'Disabled' DWord 1
        Set-RegistryValue $stylerKey 'Disabled' DWord 0
        $stylerSettings = "$stylerKey\Settings"
        New-Item -Path $stylerSettings -Force | Out-Null
        $stylerProperties = (Get-ItemProperty -LiteralPath $stylerSettings).PSObject.Properties.Name |
            Where-Object { $_ -and $_.StartsWith('controlStyles[') }
        foreach ($property in $stylerProperties) {
            Remove-ItemProperty -LiteralPath $stylerSettings -Name $property
        }
        if ($Adapter -eq 'translucent-taskbar-adaptive') {
            Set-RegistryValue $stylerSettings 'theme' String 'TranslucentTaskbar'
        } elseif ($Adapter -eq 'dock-like-adaptive') {
            Set-RegistryValue $stylerSettings 'theme' String 'DockLike'
        } else {
            Set-RegistryValue $stylerSettings 'theme' String 'FrostyGlass'
        }

        $rules = @()
        $currentTarget = $null
        foreach ($line in Get-Content -LiteralPath $adapterPath -Encoding UTF8) {
            if ($line -match '^\s*-\s+target:\s+"([^"]+)"') {
                $currentTarget = $Matches[1]
            } elseif ($currentTarget -and $line -match '^\s+styles:\s+(\[.+\])') {
                [string[]]$parsedStyles = ConvertFrom-Json -InputObject $Matches[1]
                $rules += [PSCustomObject]@{
                    Target = $currentTarget
                    Styles = $parsedStyles
                }
                $currentTarget = $null
            }
        }
        if ($rules.Count -lt 10) { throw 'Adapter parser produced too few rules' }
        for ($ruleIndex = 0; $ruleIndex -lt $rules.Count; $ruleIndex++) {
            Set-RegistryValue $stylerSettings "controlStyles[$ruleIndex].target" `
                String $rules[$ruleIndex].Target
            for ($styleIndex = 0;
                 $styleIndex -lt $rules[$ruleIndex].Styles.Count;
                 $styleIndex++) {
                Set-RegistryValue $stylerSettings `
                    "controlStyles[$ruleIndex].styles[$styleIndex]" String `
                    $rules[$ruleIndex].Styles[$styleIndex]
            }
        }
        Set-RegistryValue $stylerSettings "controlStyles[$($rules.Count)].target" String ''
        Set-RegistryValue $stylerSettings "controlStyles[$($rules.Count)].styles[0]" String ''
    }

    $changeTime = [int][DateTimeOffset]::UtcNow.ToUnixTimeSeconds()
    Set-RegistryValue $paletteKey 'SettingsChangeTime' DWord $changeTime
    Set-RegistryValue $stylerKey 'SettingsChangeTime' DWord $changeTime
    if ($Activate) {
        Get-Process -Name explorer -ErrorAction SilentlyContinue | Stop-Process -Force
        Start-Process -FilePath "$env:WINDIR\explorer.exe" -WindowStyle Hidden
    }
    Write-Output "Installed=$dllName"
    Write-Output "SHA256=$builtHash"
    Write-Output "Adapter=$Adapter"
    Write-Output "Backup=$backupDirectory"
    Write-Output "Activated=$([bool]$Activate)"
} catch {
    $_ | Out-String | Set-Content `
        -LiteralPath (Join-Path $backupDirectory 'failure.log') -Encoding UTF8
    Restore-Backup
    throw
}
