$ErrorActionPreference = 'Stop'
$workspace = Split-Path -Parent $PSScriptRoot
$backupRoot = Join-Path $workspace '.local\palette-live-backup'
$backupPointer = Join-Path $backupRoot 'baseline.txt'
if (-not (Test-Path -LiteralPath $backupPointer)) {
    $backupPointer = Join-Path $backupRoot 'latest.txt'
}
$latest = (Get-Content -LiteralPath $backupPointer -Raw).Trim()
if (-not (Test-Path -LiteralPath $latest -PathType Container)) {
    throw "Backup directory is missing: $latest"
}

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole(
        [Security.Principal.WindowsBuiltInRole]::Administrator)) {
    $nativePowerShell = "$env:windir\System32\WindowsPowerShell\v1.0\powershell.exe"
    $process = Start-Process -FilePath $nativePowerShell -Verb RunAs `
        -WindowStyle Hidden -PassThru -Wait -ArgumentList @(
            '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File',
            "`"$PSCommandPath`"")
    exit $process.ExitCode
}

$manifest = Get-Content -LiteralPath (Join-Path $latest 'manifest.json') `
    -Raw | ConvertFrom-Json
$entries = @(
    @{ Name = 'palette';
       NativePath = 'HKLM\SOFTWARE\Windhawk\Engine\Mods\local@adaptive-taskbar-palette' },
    @{ Name = 'paletteWritable';
       NativePath = 'HKLM\SOFTWARE\Windhawk\Engine\ModsWritable\local@adaptive-taskbar-palette' },
    @{ Name = 'morph';
       NativePath = 'HKLM\SOFTWARE\Windhawk\Engine\Mods\local@adaptive-taskbar-morph' },
    @{ Name = 'styler';
       NativePath = 'HKLM\SOFTWARE\Windhawk\Engine\Mods\windows-11-taskbar-styler' }
)
$nativeReg = "$env:windir\System32\reg.exe"
foreach ($entry in $entries) {
    & $nativeReg delete $entry.NativePath /f 2>$null | Out-Null
    if ($manifest.($entry.Name)) {
        & $nativeReg import (Join-Path $latest "$($entry.Name).reg") | Out-Null
        if ($LASTEXITCODE -ne 0) { throw "Failed to restore $($entry.Name)" }
    }
}
Get-Process -Name explorer -ErrorAction SilentlyContinue | Stop-Process -Force
Start-Process -FilePath "$env:WINDIR\explorer.exe" -WindowStyle Hidden
Write-Output "Restored=$latest"
