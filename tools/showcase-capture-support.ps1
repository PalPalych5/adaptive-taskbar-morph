$ErrorActionPreference = 'Stop'

if (-not ('AdaptiveShowcaseBmpWriter' -as [type])) {
    Add-Type @'
using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.IO;
using System.Runtime.InteropServices;
using System.Runtime;
using System.Threading;
using System.Threading.Tasks;

public sealed class AdaptiveShowcaseBmpWriter : IDisposable {
    private sealed class Frame {
        public byte[] Pixels;
        public int Width;
        public int Height;
        public string Path;
    }

    private readonly BlockingCollection<Frame> queue =
        new BlockingCollection<Frame>();
    private readonly ConcurrentBag<byte[]> buffers =
        new ConcurrentBag<byte[]>();
    private readonly Task[] workers;
    private bool completed;

    public AdaptiveShowcaseBmpWriter(int workerCount) {
        if (workerCount < 1 || workerCount > 16) {
            throw new ArgumentOutOfRangeException("workerCount");
        }
        workers = new Task[workerCount];
        for (int i = 0; i < workerCount; i++) {
            workers[i] = Task.Factory.StartNew(
                Worker,
                CancellationToken.None,
                TaskCreationOptions.LongRunning,
                TaskScheduler.Default);
        }
    }

    public void Enqueue(
        byte[] pixels,
        int width,
        int height,
        string path) {
        if (pixels == null) {
            throw new ArgumentNullException("pixels");
        }
        if (string.IsNullOrWhiteSpace(path)) {
            throw new ArgumentException("Frame path is empty", "path");
        }
        if (completed) {
            throw new InvalidOperationException("Writer is complete");
        }
        int stride = checked(((width * 3) + 3) & ~3);
        int expected = checked(stride * height);
        if (pixels.Length != expected) {
            throw new ArgumentException(
                "Pixel buffer length mismatch: expected=" + expected +
                " actual=" + pixels.Length,
                "pixels");
        }
        queue.Add(new Frame {
            Pixels = pixels,
            Width = width,
            Height = height,
            Path = path
        });
    }

    public byte[] RentBuffer(int length) {
        byte[] buffer;
        while (buffers.TryTake(out buffer)) {
            if (buffer.Length == length) {
                return buffer;
            }
        }
        return new byte[length];
    }

    public void PreallocateBuffers(int length, int count) {
        if (length <= 0 || count <= 0) {
            throw new ArgumentOutOfRangeException(
                "Buffer dimensions must be positive");
        }
        for (int index = 0; index < count; index++) {
            buffers.Add(new byte[length]);
        }
    }

    public void Complete() {
        if (completed) {
            return;
        }
        completed = true;
        queue.CompleteAdding();
        Task.WaitAll(workers);
    }

    private void Worker() {
        foreach (Frame frame in queue.GetConsumingEnumerable()) {
            try {
                WriteBmp(frame);
            }
            finally {
                buffers.Add(frame.Pixels);
            }
        }
    }

    private static void WriteBmp(Frame frame) {
        int imageSize = frame.Pixels.Length;
        int fileSize = checked(54 + imageSize);
        string directory = Path.GetDirectoryName(frame.Path);
        if (string.IsNullOrEmpty(directory) ||
            !Directory.Exists(directory)) {
            throw new DirectoryNotFoundException(
                "Frame directory is missing: " + directory);
        }
        using (var stream = new FileStream(
            frame.Path,
            FileMode.Create,
            FileAccess.Write,
            FileShare.Read,
            1024 * 1024,
            FileOptions.SequentialScan))
        using (var writer = new BinaryWriter(stream)) {
            writer.Write((byte)'B');
            writer.Write((byte)'M');
            writer.Write(fileSize);
            writer.Write((short)0);
            writer.Write((short)0);
            writer.Write(54);
            writer.Write(40);
            writer.Write(frame.Width);
            writer.Write(-frame.Height);
            writer.Write((short)1);
            writer.Write((short)24);
            writer.Write(0);
            writer.Write(imageSize);
            writer.Write(0);
            writer.Write(0);
            writer.Write(0);
            writer.Write(0);
            writer.Write(frame.Pixels);
        }
    }

    public void Dispose() {
        try {
            Complete();
        }
        finally {
            queue.Dispose();
        }
    }
}

public sealed class AdaptiveShowcaseNativeCapture {
    [StructLayout(LayoutKind.Sequential)]
    private struct BitmapInfoHeader {
        public uint Size;
        public int Width;
        public int Height;
        public ushort Planes;
        public ushort BitCount;
        public uint Compression;
        public uint SizeImage;
        public int XPelsPerMeter;
        public int YPelsPerMeter;
        public uint ClrUsed;
        public uint ClrImportant;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct BitmapInfo {
        public BitmapInfoHeader Header;
        public uint Colors;
    }

    [DllImport("user32.dll")]
    private static extern IntPtr GetDC(IntPtr hWnd);

    [DllImport("user32.dll")]
    private static extern int ReleaseDC(IntPtr hWnd, IntPtr hDc);

    [DllImport("gdi32.dll")]
    private static extern IntPtr CreateCompatibleDC(IntPtr hDc);

    [DllImport("gdi32.dll")]
    private static extern bool DeleteDC(IntPtr hDc);

    [DllImport("gdi32.dll")]
    private static extern IntPtr CreateDIBSection(
        IntPtr hDc,
        ref BitmapInfo bitmapInfo,
        uint usage,
        out IntPtr bits,
        IntPtr section,
        uint offset);

    [DllImport("gdi32.dll")]
    private static extern IntPtr SelectObject(
        IntPtr hDc,
        IntPtr hObject);

    [DllImport("gdi32.dll")]
    private static extern bool DeleteObject(IntPtr hObject);

    [DllImport("gdi32.dll", SetLastError = true)]
    private static extern bool BitBlt(
        IntPtr destination,
        int destinationX,
        int destinationY,
        int width,
        int height,
        IntPtr source,
        int sourceX,
        int sourceY,
        uint rasterOperation);

    [DllImport("winmm.dll")]
    private static extern uint timeBeginPeriod(uint period);

    [DllImport("winmm.dll")]
    private static extern uint timeEndPeriod(uint period);

    private readonly AdaptiveShowcaseBmpWriter writer;
    private readonly string directory;
    private readonly int left;
    private readonly int top;
    private readonly int width;
    private readonly int height;
    private readonly int frameCount;
    private readonly double intervalMilliseconds;
    private readonly double[] timestamps;
    private readonly bool[] completedFrames;
    private readonly object stateLock = new object();
    private readonly ManualResetEventSlim startGate =
        new ManualResetEventSlim(false);
    private Task[] captureTasks;
    private System.Diagnostics.Stopwatch stopwatch;
    private GCLatencyMode originalLatency;
    private int capturedCount;
    private Exception error;

    public AdaptiveShowcaseNativeCapture(
        AdaptiveShowcaseBmpWriter writer,
        string directory,
        int left,
        int top,
        int width,
        int height,
        int frameCount,
        double intervalMilliseconds) {
        if (writer == null) {
            throw new ArgumentNullException("writer");
        }
        if (!Directory.Exists(directory)) {
            throw new DirectoryNotFoundException(directory);
        }
        if (width <= 0 || height <= 0 || frameCount <= 0 ||
            intervalMilliseconds <= 0) {
            throw new ArgumentOutOfRangeException(
                "Capture dimensions and timing must be positive");
        }
        this.writer = writer;
        this.directory = directory;
        this.left = left;
        this.top = top;
        this.width = width;
        this.height = height;
        this.frameCount = frameCount;
        this.intervalMilliseconds = intervalMilliseconds;
        timestamps = new double[frameCount];
        completedFrames = new bool[frameCount];
    }

    public int CapturedCount {
        get { return Volatile.Read(ref capturedCount); }
    }

    public Exception Error {
        get {
            lock (stateLock) {
                return error;
            }
        }
    }

    public double[] Timestamps {
        get {
            var copy = new double[timestamps.Length];
            Array.Copy(timestamps, copy, timestamps.Length);
            return copy;
        }
    }

    public void Start() {
        if (captureTasks != null) {
            throw new InvalidOperationException("Capture already started");
        }
        int stride = checked(((width * 3) + 3) & ~3);
        int byteCount = checked(stride * height);
        writer.PreallocateBuffers(byteCount, frameCount);
        GC.Collect();
        GC.WaitForPendingFinalizers();
        originalLatency = GCSettings.LatencyMode;
        GCSettings.LatencyMode = GCLatencyMode.SustainedLowLatency;
        timeBeginPeriod(1);

        int workerCount = Math.Min(3, frameCount);
        captureTasks = new Task[workerCount];
        for (int workerIndex = 0;
             workerIndex < workerCount;
             workerIndex++) {
            int capturedWorkerIndex = workerIndex;
            captureTasks[workerIndex] = Task.Factory.StartNew(
                () => CaptureWorker(capturedWorkerIndex, workerCount),
                CancellationToken.None,
                TaskCreationOptions.LongRunning,
                TaskScheduler.Default);
        }
        stopwatch = System.Diagnostics.Stopwatch.StartNew();
        startGate.Set();
    }

    public void Wait() {
        if (captureTasks == null) {
            throw new InvalidOperationException("Capture was not started");
        }
        try {
            Task.WaitAll(captureTasks);
        }
        finally {
            timeEndPeriod(1);
            GCSettings.LatencyMode = originalLatency;
        }
        Exception captureError = Error;
        if (captureError != null) {
            throw new InvalidOperationException(
                "Native capture failed",
                captureError);
        }
    }

    private void CaptureWorker(int workerIndex, int workerCount) {
        IntPtr screenDc = IntPtr.Zero;
        IntPtr memoryDc = IntPtr.Zero;
        IntPtr bitmap = IntPtr.Zero;
        IntPtr oldBitmap = IntPtr.Zero;
        try {
            Thread.CurrentThread.Priority = ThreadPriority.Highest;
            int stride = checked(((width * 3) + 3) & ~3);
            int byteCount = checked(stride * height);
            var bitmapInfo = new BitmapInfo();
            bitmapInfo.Header.Size =
                (uint)Marshal.SizeOf(typeof(BitmapInfoHeader));
            bitmapInfo.Header.Width = width;
            bitmapInfo.Header.Height = -height;
            bitmapInfo.Header.Planes = 1;
            bitmapInfo.Header.BitCount = 24;
            bitmapInfo.Header.Compression = 0;
            bitmapInfo.Header.SizeImage = (uint)byteCount;

            screenDc = GetDC(IntPtr.Zero);
            if (screenDc == IntPtr.Zero) {
                throw new InvalidOperationException(
                    "GetDC failed");
            }
            memoryDc = CreateCompatibleDC(screenDc);
            if (memoryDc == IntPtr.Zero) {
                throw new InvalidOperationException(
                    "CreateCompatibleDC failed");
            }
            IntPtr bits;
            bitmap = CreateDIBSection(
                screenDc,
                ref bitmapInfo,
                0,
                out bits,
                IntPtr.Zero,
                0);
            if (bitmap == IntPtr.Zero || bits == IntPtr.Zero) {
                throw new InvalidOperationException(
                    "CreateDIBSection failed");
            }
            oldBitmap = SelectObject(memoryDc, bitmap);

            startGate.Wait();
            for (int index = workerIndex;
                 index < frameCount;
                 index += workerCount) {
                double target = index * intervalMilliseconds;
                WaitUntil(stopwatch, target);
                timestamps[index] =
                    stopwatch.Elapsed.TotalMilliseconds;
                if (!BitBlt(
                        memoryDc,
                        0,
                        0,
                        width,
                        height,
                        screenDc,
                        left,
                        top,
                        0x40CC0020)) {
                    throw new InvalidOperationException(
                        "BitBlt failed at frame " + (index + 1) +
                        ", win32=" + Marshal.GetLastWin32Error());
                }
                byte[] pixels = writer.RentBuffer(byteCount);
                Marshal.Copy(bits, pixels, 0, pixels.Length);
                string path = Path.Combine(
                    directory,
                    "frame-" + (index + 1).ToString("D3") + ".bmp");
                writer.Enqueue(pixels, width, height, path);
                lock (stateLock) {
                    completedFrames[index] = true;
                    while (capturedCount < frameCount &&
                           completedFrames[capturedCount]) {
                        capturedCount++;
                    }
                    Volatile.Write(
                        ref capturedCount,
                        capturedCount);
                }
            }
        }
        catch (Exception ex) {
            lock (stateLock) {
                if (error == null) {
                    error = ex;
                }
            }
        }
        finally {
            if (memoryDc != IntPtr.Zero &&
                oldBitmap != IntPtr.Zero) {
                SelectObject(memoryDc, oldBitmap);
            }
            if (bitmap != IntPtr.Zero) {
                DeleteObject(bitmap);
            }
            if (memoryDc != IntPtr.Zero) {
                DeleteDC(memoryDc);
            }
            if (screenDc != IntPtr.Zero) {
                ReleaseDC(IntPtr.Zero, screenDc);
            }
        }
    }

    private static void WaitUntil(
        System.Diagnostics.Stopwatch stopwatch,
        double targetMilliseconds) {
        while (true) {
            double remaining =
                targetMilliseconds - stopwatch.Elapsed.TotalMilliseconds;
            if (remaining <= 0) {
                return;
            }
            if (remaining > 3) {
                Thread.Sleep(Math.Max(1, (int)remaining - 1));
            }
            else {
                Thread.SpinWait(64);
            }
        }
    }
}
'@
}

function Get-ShowcaseFrameCount {
    param(
        [Parameter(Mandatory)]
        [double]$DurationSeconds,

        [Parameter(Mandatory)]
        [int]$FramesPerSecond
    )

    if ($DurationSeconds -le 0 -or $FramesPerSecond -le 0) {
        throw 'Showcase duration and frame rate must be positive'
    }

    return [int][Math]::Round(
        $DurationSeconds * $FramesPerSecond,
        [MidpointRounding]::AwayFromZero)
}

function Get-ShowcaseTimeline {
    return [pscustomobject]@{
        DurationSeconds = 9
        FramesPerSecond = 30
        FrameCount = 270
        DesktopEndFrame = 24
        WindowedStartFrame = 25
        WindowedSampleFrame = 66
        MorphStartFrame = 67
        MaximizeFrame = 85
        CoolSampleFrame = 120
        WarmStartFrame = 121
        WarmSourceFinalFrame = 125
        WarmStableFrame = 142
        WarmSampleFrame = 174
        MixedStartFrame = 175
        MixedSourceFinalFrame = 179
        MixedStableFrame = 196
        MixedSampleFrame = 270
    }
}

function Get-ShowcaseGifDelayCentiseconds {
    param(
        [Parameter(Mandatory)]
        [ValidateRange(1, [int]::MaxValue)]
        [int]$FrameIndex
    )

    if (($FrameIndex % 3) -eq 0) {
        return 4
    }
    return 3
}

if (-not ('AdaptiveShowcaseSystemParameters' -as [type])) {
    Add-Type @'
using System;
using System.ComponentModel;
using System.Runtime.InteropServices;

public static class AdaptiveShowcaseSystemParameters {
    private const uint SPI_GETANIMATION = 0x0048;
    private const uint SPI_SETANIMATION = 0x0049;
    private const uint SPIF_SENDCHANGE = 0x0002;

    [StructLayout(LayoutKind.Sequential)]
    private struct ANIMATIONINFO {
        public uint cbSize;
        public int iMinAnimate;
    }

    [DllImport("user32.dll", SetLastError = true)]
    private static extern bool SystemParametersInfo(
        uint action,
        uint parameter,
        ref ANIMATIONINFO animationInfo,
        uint flags);

    public static bool GetAnimationEnabled() {
        ANIMATIONINFO animationInfo = new ANIMATIONINFO {
            cbSize = (uint)Marshal.SizeOf(typeof(ANIMATIONINFO))
        };
        if (!SystemParametersInfo(
                SPI_GETANIMATION,
                animationInfo.cbSize,
                ref animationInfo,
                0)) {
            throw new Win32Exception(Marshal.GetLastWin32Error());
        }
        return animationInfo.iMinAnimate != 0;
    }

    public static void SetAnimationEnabled(bool enabled) {
        ANIMATIONINFO animationInfo = new ANIMATIONINFO {
            cbSize = (uint)Marshal.SizeOf(typeof(ANIMATIONINFO)),
            iMinAnimate = enabled ? 1 : 0
        };
        if (!SystemParametersInfo(
                SPI_SETANIMATION,
                animationInfo.cbSize,
                ref animationInfo,
                SPIF_SENDCHANGE)) {
            throw new Win32Exception(Marshal.GetLastWin32Error());
        }
    }
}
'@
}

function Get-ShowcaseSystemAnimationEnabled {
    return [AdaptiveShowcaseSystemParameters]::GetAnimationEnabled()
}

function Set-ShowcaseSystemAnimationEnabled {
    param(
        [Parameter(Mandatory)]
        [bool]$Enabled
    )

    [AdaptiveShowcaseSystemParameters]::SetAnimationEnabled($Enabled)
    $actual = Get-ShowcaseSystemAnimationEnabled
    if ($actual -ne $Enabled) {
        throw (
            'Windows system animation state did not match the requested ' +
            "value: requested=$Enabled actual=$actual"
        )
    }
}

function Invoke-ShowcaseTransaction {
    param(
        [Parameter(Mandatory)]
        [scriptblock]$Enter,

        [Parameter(Mandatory)]
        [scriptblock]$Action,

        [Parameter(Mandatory)]
        [scriptblock]$Restore,

        [Parameter(Mandatory)]
        [scriptblock]$Verify
    )

    $failure = $null
    try {
        & $Enter
        & $Action
    }
    catch {
        $failure = $_
    }

    try {
        & $Restore
    }
    catch {
        if (-not $failure) {
            $failure = $_
        }
        else {
            $failure = [Management.Automation.ErrorRecord]::new(
                [InvalidOperationException]::new(
                    "$($failure.Exception.Message); restore failed: " +
                    $_.Exception.Message),
                'ShowcaseRestoreFailed',
                [Management.Automation.ErrorCategory]::InvalidResult,
                $null)
        }
    }

    try {
        & $Verify
    }
    catch {
        if (-not $failure) {
            $failure = $_
        }
        else {
            $failure = [Management.Automation.ErrorRecord]::new(
                [InvalidOperationException]::new(
                    "$($failure.Exception.Message); restore verification " +
                    "failed: $($_.Exception.Message)"),
                'ShowcaseRestoreVerificationFailed',
                [Management.Automation.ErrorCategory]::InvalidResult,
                $null)
        }
    }

    if ($failure) {
        throw $failure
    }
}

function Get-ShowcaseFileHash {
    param(
        [Parameter(Mandatory)]
        [string]$Path
    )

    $stream = [IO.File]::OpenRead($Path)
    try {
        $sha256 = [Security.Cryptography.SHA256]::Create()
        try {
            return (
                [BitConverter]::ToString(
                    $sha256.ComputeHash($stream)
                ) -replace '-', ''
            )
        }
        finally {
            $sha256.Dispose()
        }
    }
    finally {
        $stream.Dispose()
    }
}

function New-ShowcaseDirectoryManifest {
    param(
        [Parameter(Mandatory)]
        [string]$Path
    )

    if (-not (Test-Path -LiteralPath $Path -PathType Container)) {
        throw "Directory does not exist: $Path"
    }

    $resolvedRoot =
        (Resolve-Path -LiteralPath $Path).Path.TrimEnd('\')
    return @(
        Get-ChildItem -LiteralPath $Path -File -Recurse |
            Sort-Object FullName |
            ForEach-Object {
                [pscustomobject]@{
                    RelativePath = $_.FullName.
                        Substring($resolvedRoot.Length).
                        TrimStart('\')
                    Length = $_.Length
                    SHA256 = Get-ShowcaseFileHash -Path $_.FullName
                }
            }
    )
}

function Test-ShowcaseDirectoryManifest {
    param(
        [Parameter(Mandatory)]
        [string]$Path,

        [Parameter(Mandatory)]
        [AllowEmptyCollection()]
        [object[]]$Manifest
    )

    if (-not (Test-Path -LiteralPath $Path -PathType Container)) {
        return $false
    }

    $current = @(New-ShowcaseDirectoryManifest -Path $Path)
    if ($current.Count -ne $Manifest.Count) {
        return $false
    }

    for ($index = 0; $index -lt $current.Count; $index++) {
        if (
            $current[$index].RelativePath -ne
                $Manifest[$index].RelativePath -or
            $current[$index].Length -ne $Manifest[$index].Length -or
            $current[$index].SHA256 -ne $Manifest[$index].SHA256
        ) {
            return $false
        }
    }
    return $true
}

function Test-ShowcaseCaptureTiming {
    param(
        [Parameter(Mandatory)]
        [double[]]$TimestampsMilliseconds,

        [Parameter(Mandatory)]
        [int]$ExpectedFrames,

        [Parameter(Mandatory)]
        [double]$ExpectedDurationMilliseconds
    )

    $count = $TimestampsMilliseconds.Count
    $duration = if ($count -gt 1) {
        $TimestampsMilliseconds[-1] - $TimestampsMilliseconds[0]
    }
    else {
        0
    }
    $gaps = for ($index = 1; $index -lt $count; $index++) {
        $TimestampsMilliseconds[$index] -
            $TimestampsMilliseconds[$index - 1]
    }
    $maxGap = if ($gaps.Count) {
        ($gaps | Measure-Object -Maximum).Maximum
    }
    else {
        0
    }
    $maxGapAfterFrame = if ($gaps.Count) {
        [Array]::IndexOf([double[]]$gaps, [double]$maxGap) + 1
    }
    else {
        0
    }
    $minGap = if ($gaps.Count) {
        ($gaps | Measure-Object -Minimum).Minimum
    }
    else {
        0
    }

    $expectedCapturedDuration =
        $ExpectedDurationMilliseconds *
        (($ExpectedFrames - 1) / [double]$ExpectedFrames)
    $durationTolerance = 250
    $isValid =
        $count -eq $ExpectedFrames -and
        [Math]::Abs($duration - $expectedCapturedDuration) -le
            $durationTolerance -and
        $maxGap -lt 60 -and
        $minGap -ge 10

    return [pscustomobject]@{
        IsValid = $isValid
        FrameCount = $count
        DurationMilliseconds = $duration
        MaximumGapMilliseconds = $maxGap
        MaximumGapAfterFrame = $maxGapAfterFrame
        MinimumGapMilliseconds = $minGap
    }
}

function Start-ShowcaseFrameWriters {
    param(
        [ValidateRange(1, 16)]
        [int]$Count = 2
    )

    return [AdaptiveShowcaseBmpWriter]::new($Count)
}

function Complete-ShowcaseFrameWriters {
    param(
        [Parameter(Mandatory)]
        [AdaptiveShowcaseBmpWriter]$Writer
    )

    $Writer.Complete()
}
