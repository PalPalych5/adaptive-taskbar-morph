$ErrorActionPreference = 'Stop'

$supportPath = Join-Path $PSScriptRoot 'showcase-capture-support.ps1'
if (-not (Test-Path -LiteralPath $supportPath -PathType Leaf)) {
    throw "Showcase capture support is missing: $supportPath"
}
. $supportPath

function Assert-Equal($Actual, $Expected, [string]$Message) {
    if ($Actual -ne $Expected) {
        throw "$Message. Expected '$Expected', got '$Actual'"
    }
}

function Assert-True([bool]$Condition, [string]$Message) {
    if (-not $Condition) {
        throw $Message
    }
}

$timeline = Get-ShowcaseTimeline
$frameCount = Get-ShowcaseFrameCount `
    -DurationSeconds $timeline.DurationSeconds `
    -FramesPerSecond $timeline.FramesPerSecond
Assert-Equal $frameCount 270 'Nine seconds at 30 FPS must use 270 frames'
Assert-Equal $timeline.DesktopEndFrame 24 `
    'Desktop must remain visible for 0.8 seconds'
Assert-Equal $timeline.WindowedStartFrame 25 `
    'Windowed entrance must start after the Desktop hold'
Assert-Equal $timeline.WindowedSampleFrame 66 `
    'Windowed snapshot must follow the entrance and stable hold'
Assert-Equal $timeline.MorphStartFrame 67 `
    'Maximized morph must start after entrance and Windowed hold'
Assert-Equal $timeline.MaximizeFrame 85 `
    'Real maximize must follow the 0.6 second controlled morph'
Assert-Equal $timeline.WarmStartFrame 121 `
    'Warm must start after the 1.2 second stable Cool scene'
Assert-Equal $timeline.WarmSourceFinalFrame 125 `
    'Warm source must leave time for sampling and taskbar animation'
Assert-Equal $timeline.WarmStableFrame 142 `
    'Warm source and taskbar transition must total 0.7 seconds'
Assert-Equal $timeline.MixedStartFrame 175 `
    'Mixed must start after the 1.8 second Warm scene'
Assert-Equal $timeline.MixedSourceFinalFrame 179 `
    'Mixed source must leave time for sampling and taskbar animation'
Assert-Equal $timeline.MixedStableFrame 196 `
    'Mixed source and taskbar transition must total 0.7 seconds'
Assert-Equal (
    $timeline.FrameCount - $timeline.MixedStableFrame + 1
) 75 'Stable Mixed must occupy the final 2.5 seconds'

$delays = 1..9 | ForEach-Object {
    Get-ShowcaseGifDelayCentiseconds -FrameIndex $_
}
Assert-Equal ($delays -join ',') '3,3,4,3,3,4,3,3,4' `
    'GIF delays must average exactly 30 FPS'
Assert-Equal (($delays | Measure-Object -Sum).Sum) 30 `
    'Nine GIF frames must span 300 milliseconds'

$allDelays = 1..$timeline.FrameCount | ForEach-Object {
    Get-ShowcaseGifDelayCentiseconds -FrameIndex $_
}
Assert-Equal (($allDelays | Measure-Object -Sum).Sum) 900 `
    'The encoded GIF timeline must span exactly nine seconds'

$animationBefore = Get-ShowcaseSystemAnimationEnabled
try {
    Set-ShowcaseSystemAnimationEnabled -Enabled $animationBefore
    Assert-Equal (Get-ShowcaseSystemAnimationEnabled) $animationBefore `
        'System animation helper must preserve the requested state'
}
finally {
    Set-ShowcaseSystemAnimationEnabled -Enabled $animationBefore
}

$events = [Collections.Generic.List[string]]::new()
$failed = $false
try {
    Invoke-ShowcaseTransaction `
        -Enter {
            $events.Add('enter')
        } `
        -Action {
            $events.Add('action')
            throw 'capture failure'
        } `
        -Restore {
            $events.Add('restore')
        } `
        -Verify {
            $events.Add('verify')
        }
}
catch {
    $failed = $_.Exception.Message -eq 'capture failure'
}
Assert-True $failed 'Capture failures must be rethrown'
Assert-Equal ($events -join ',') 'enter,action,restore,verify' `
    'Restore and verify must run after a capture failure'

$testRoot = Join-Path ([IO.Path]::GetTempPath()) `
    ('adaptive-showcase-test-' + [Guid]::NewGuid().ToString('N'))
$pinnedDirectory = Join-Path $testRoot 'TaskBar'
New-Item -ItemType Directory -Path $pinnedDirectory -Force | Out-Null
try {
    Set-Content -LiteralPath (Join-Path $pinnedDirectory 'Explorer.lnk') `
        -Value 'explorer' -Encoding ASCII
    Set-Content -LiteralPath (Join-Path $pinnedDirectory 'Chrome.lnk') `
        -Value 'chrome' -Encoding ASCII
    $manifest = New-ShowcaseDirectoryManifest -Path $pinnedDirectory
    Assert-True (
        Test-ShowcaseDirectoryManifest `
            -Path $pinnedDirectory `
            -Manifest $manifest
    ) 'Unchanged pinned shortcuts must match the backup manifest'

    Set-Content -LiteralPath (Join-Path $pinnedDirectory 'Chrome.lnk') `
        -Value 'changed' -Encoding ASCII
    Assert-True (-not (
        Test-ShowcaseDirectoryManifest `
            -Path $pinnedDirectory `
            -Manifest $manifest
    )) 'Changed pinned shortcuts must fail backup verification'
}
finally {
    Remove-Item -LiteralPath $testRoot -Recurse -Force
}

Add-Type -AssemblyName System.Drawing
Add-Type -AssemblyName System.Windows.Forms
$writerRoot = Join-Path ([IO.Path]::GetTempPath()) `
    ('adaptive-showcase-writer-' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $writerRoot -Force | Out-Null
try {
    $writer = Start-ShowcaseFrameWriters -Count 2
    foreach ($index in 1..12) {
        $bitmap = [Drawing.Bitmap]::new(
            1920,
            240,
            [Drawing.Imaging.PixelFormat]::Format24bppRgb)
        $graphics = [Drawing.Graphics]::FromImage($bitmap)
        try {
            $graphics.Clear([Drawing.Color]::CornflowerBlue)
        }
        finally {
            $graphics.Dispose()
        }
        $rectangle =
            [Drawing.Rectangle]::new(0, 0, 1920, 240)
        $bitmapData = $bitmap.LockBits(
            $rectangle,
            [Drawing.Imaging.ImageLockMode]::ReadOnly,
            [Drawing.Imaging.PixelFormat]::Format24bppRgb)
        try {
            $pixelBytes = [byte[]]::new(
                [Math]::Abs($bitmapData.Stride) * 240)
            [Runtime.InteropServices.Marshal]::Copy(
                $bitmapData.Scan0,
                $pixelBytes,
                0,
                $pixelBytes.Length)
        }
        finally {
            $bitmap.UnlockBits($bitmapData)
            $bitmap.Dispose()
        }
        $writer.Enqueue(
            $pixelBytes,
            1920,
            240,
            (Join-Path $writerRoot (
                'frame-{0:D2}.bmp' -f $index
            )))
    }
    Complete-ShowcaseFrameWriters -Writer $writer
    $writer.Dispose()
    Assert-Equal (
        Get-ChildItem -LiteralPath $writerRoot -Filter '*.bmp'
    ).Count 12 'Background frame writers must drain every queued BMP'
    $written = [Drawing.Bitmap]::FromFile(
        (Join-Path $writerRoot 'frame-12.bmp'))
    try {
        Assert-Equal $written.Width 1920 `
            'Background frame writer must preserve width'
        Assert-Equal $written.Height 240 `
            'Background frame writer must preserve height'
    }
    finally {
        $written.Dispose()
    }
}
finally {
    Remove-Item -LiteralPath $writerRoot -Recurse -Force
}

$nativeCaptureRoot = Join-Path ([IO.Path]::GetTempPath()) `
    ('adaptive-showcase-native-' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $nativeCaptureRoot -Force | Out-Null
try {
    $nativeWriter = Start-ShowcaseFrameWriters -Count 2
    $screen = [Windows.Forms.Screen]::PrimaryScreen.Bounds
    $nativeCapture = [AdaptiveShowcaseNativeCapture]::new(
        $nativeWriter,
        $nativeCaptureRoot,
        $screen.Left,
        [Math]::Max($screen.Top, $screen.Bottom - 120),
        [Math]::Min(320, $screen.Width),
        [Math]::Min(120, $screen.Height),
        12,
        (1000 / 30))
    $nativeCapture.Start()
    $nativeCapture.Wait()
    Complete-ShowcaseFrameWriters -Writer $nativeWriter
    $nativeWriter.Dispose()
    Assert-Equal (
        Get-ChildItem -LiteralPath $nativeCaptureRoot -Filter '*.bmp'
    ).Count 12 'Native capture must write every real frame'
    $nativeTiming = Test-ShowcaseCaptureTiming `
        -TimestampsMilliseconds @($nativeCapture.Timestamps) `
        -ExpectedFrames 12 `
        -ExpectedDurationMilliseconds 400
    Assert-True $nativeTiming.IsValid `
        'Native capture timestamps must satisfy the 30 FPS gate'
    Assert-True ($nativeTiming.MaximumGapMilliseconds -lt 50) `
        'Native capture gaps must stay below 50 ms'
}
finally {
    Remove-Item -LiteralPath $nativeCaptureRoot -Recurse -Force
}

$timestamps = 0..269 | ForEach-Object {
    [TimeSpan]::FromTicks($_ * 333333).TotalMilliseconds
}
$timing = Test-ShowcaseCaptureTiming `
    -TimestampsMilliseconds $timestamps `
    -ExpectedFrames 270 `
    -ExpectedDurationMilliseconds 9000
Assert-True $timing.IsValid 'Ideal 30 FPS timestamps must pass'

$singleFrameJitter = [double[]]$timestamps.Clone()
$singleFrameJitter[100] += 22
$timing = Test-ShowcaseCaptureTiming `
    -TimestampsMilliseconds $singleFrameJitter `
    -ExpectedFrames 270 `
    -ExpectedDurationMilliseconds 9000
Assert-True $timing.IsValid `
    'A sub-60 ms single-frame scheduling jitter must pass'

$twoFrameStall = [double[]]$timestamps.Clone()
$twoFrameStall[100] += 34
$timing = Test-ShowcaseCaptureTiming `
    -TimestampsMilliseconds $twoFrameStall `
    -ExpectedFrames 270 `
    -ExpectedDurationMilliseconds 9000
Assert-True (-not $timing.IsValid) `
    'A two-frame scheduling stall must fail'

$timestamps[100] += 250
$timing = Test-ShowcaseCaptureTiming `
    -TimestampsMilliseconds $timestamps `
    -ExpectedFrames 270 `
    -ExpectedDurationMilliseconds 9000
Assert-True (-not $timing.IsValid) 'A 250 ms capture stall must fail'

Write-Output 'showcase pipeline tests passed'
