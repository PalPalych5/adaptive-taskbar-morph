param(
    [Parameter(Mandatory)]
    [string]$FrameDirectory,

    [Parameter(Mandatory)]
    [string]$ReadyPath,

    [Parameter(Mandatory)]
    [string]$GoPath,

    [Parameter(Mandatory)]
    [string]$ResultPath,

    [int]$Left,
    [int]$Top,
    [int]$Width,
    [int]$Height,
    [int]$FrameCount = 210,
    [int]$FramesPerSecond = 30
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'showcase-capture-support.ps1')

$writer = $null
try {
    [Diagnostics.Process]::GetCurrentProcess().PriorityClass =
        [Diagnostics.ProcessPriorityClass]::High
    if (-not (Test-Path -LiteralPath $FrameDirectory -PathType Container)) {
        throw "Frame directory is missing: $FrameDirectory"
    }
    $writer = Start-ShowcaseFrameWriters -Count 2
    $capture = [AdaptiveShowcaseNativeCapture]::new(
        $writer,
        $FrameDirectory,
        $Left,
        $Top,
        $Width,
        $Height,
        $FrameCount,
        (1000 / $FramesPerSecond))

    Set-Content -LiteralPath $ReadyPath -Value 'ready' -Encoding ASCII
    while (-not (Test-Path -LiteralPath $GoPath -PathType Leaf)) {
        Start-Sleep -Milliseconds 1
    }

    $capture.Start()
    $capture.Wait()
    Complete-ShowcaseFrameWriters -Writer $writer
    $writer.Dispose()
    $writer = $null

    [double[]]$timestamps = $capture.Timestamps
    $timing = Test-ShowcaseCaptureTiming `
        -TimestampsMilliseconds $timestamps `
        -ExpectedFrames $FrameCount `
        -ExpectedDurationMilliseconds (
            1000 * $FrameCount / $FramesPerSecond
        )
    [pscustomobject]@{
        Success = $true
        Timing = $timing
        Timestamps = $timestamps
    } |
        ConvertTo-Json -Depth 5 |
        Set-Content -LiteralPath $ResultPath -Encoding UTF8
}
catch {
    [pscustomobject]@{
        Success = $false
        Error = ($_ | Out-String)
    } |
        ConvertTo-Json -Depth 3 |
        Set-Content -LiteralPath $ResultPath -Encoding UTF8
    exit 1
}
finally {
    if ($writer) {
        $writer.Dispose()
    }
}
