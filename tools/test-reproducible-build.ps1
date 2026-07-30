$ErrorActionPreference = 'Stop'

$workspace = Split-Path -Parent $PSScriptRoot
$buildScript = Join-Path $PSScriptRoot 'build-adaptive.ps1'
$buildOutput =
    Join-Path $workspace '.adaptive-taskbar-morph-build-test.dll'
$firstOutput =
    Join-Path $workspace '.local\reproducible-build-first.dll'
New-Item -ItemType Directory -Path (Split-Path -Parent $firstOutput) `
    -Force | Out-Null

function Get-Sha256 {
    param([Parameter(Mandatory = $true)][string]$Path)

    $stream = [System.IO.File]::OpenRead($Path)
    try {
        $sha256 = [System.Security.Cryptography.SHA256]::Create()
        try {
            $bytes = $sha256.ComputeHash($stream)
        } finally {
            $sha256.Dispose()
        }
    } finally {
        $stream.Dispose()
    }

    return ([System.BitConverter]::ToString($bytes)).Replace('-', '')
}

& $buildScript
Copy-Item -LiteralPath $buildOutput `
    -Destination $firstOutput -Force
& $buildScript

$firstHash = Get-Sha256 -Path $firstOutput
$secondHash = Get-Sha256 -Path $buildOutput
if ($firstHash -ne $secondHash) {
    throw (
        'Production build is not reproducible: ' +
        "first=$firstHash second=$secondHash"
    )
}

Write-Output "reproducible production build passed: SHA256=$secondHash"
