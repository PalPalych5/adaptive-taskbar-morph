(() => {
  if (new URLSearchParams(location.search).get('demo') !== 'short') return;
  const body = document.body;
  body.classList.add('short-demo');
  const all = [...document.querySelectorAll('[data-scene]')];
  const route = ['news', 'shop', 'music'];
  all.forEach(scene => { scene.hidden = !route.includes(scene.dataset.scene); });
  const reduced = matchMedia('(prefers-reduced-motion: reduce)');
  const panel = document.querySelector('#short-panel');
  const status = document.querySelector('#short-status');
  const countdown = document.querySelector('#short-countdown');
  const preview = document.querySelector('#short-preview');
  const record = document.querySelector('#short-record');
  const choose = document.querySelector('#short-folder');
  let frame = 0, started = 0, previousTime = 0, distance = 0, position = 0;
  let running = false, finishing = false, selecting = false, folder = null;
  let stream = null, recorder = null, chunks = [], captureInfo = null;
  let cancelReason = '';
  let cancelled = false, captureStarted = 0, captureStopped = 0, maxGap = 0;
  const supported = !!(navigator.mediaDevices?.getDisplayMedia && window.MediaRecorder && window.showDirectoryPicker);
  function controls() {
    preview.disabled = reduced.matches || running || finishing || selecting;
    choose.disabled = !supported || running || finishing || selecting;
    record.disabled = !supported || !folder || reduced.matches || running || finishing || selecting;
  }
  function setState(state, message) {
    body.dataset.demoState = state;
    status.textContent = message;
    controls();
  }
  function stopTracks() {
    const old = stream;
    stream = null;
    old?.getTracks().forEach(track => track.stop());
  }
  function endCapture() {
    if (recorder && recorder.state !== 'inactive') {
      captureStopped = performance.now();
      finishing = true;
      recorder.stop();
    } else stopTracks();
  }
  function abort(message = 'Take cancelled with Escape. Start a new take.') {
    if (!running && !selecting) return;
    cancelled = true;
    cancelReason = message;
    running = false;
    cancelAnimationFrame(frame);
    countdown.hidden = true;
    // Keep UI out of the last encoded frame until the recorder has stopped.
    endCapture();
    if (!finishing) body.classList.remove('take-running');
    setState('cancelled', message);
  }
  function tick(now) {
    if (!running) return;
    const gap = now - previousTime;
    previousTime = now;
    maxGap = Math.max(maxGap, gap);
    // Measure stalls for later quality review; never discard a take for encoder startup load.
    const elapsed = now - started;
    if (elapsed < 3000) {
      countdown.textContent = String(Math.ceil((3000 - elapsed) / 1000));
    } else {
      countdown.hidden = true;
      // Reset the visible timeline to the actual recorder start frame.
      if (!captureStarted) {
        captureStarted = now;
        if (recorder) recorder.start(1000);
        setState('recording', 'Recording');
      }
      const takeTime = now - captureStarted;
      position = distance * Math.max(0, Math.min(1, (takeTime - 1000) / 30000));
      scrollTo({ top: position, behavior: 'instant' });
      if (takeTime >= 32000) {
        running = false;
        endCapture();
        if (!finishing) body.classList.remove('take-running');
        setState('complete', recorder ? 'Saving source recording...' : 'Preview complete / 32 seconds');
        return;
      }
    }
    frame = requestAnimationFrame(tick);
  }
  function start() {
    if (reduced.matches || running || finishing || document.hidden) return;
    cancelled = false;
    cancelReason = '';
    chunks = [];
    captureStarted = 0;
    captureStopped = 0;
    maxGap = 0;
    position = 0;
    distance = Math.max(0, document.documentElement.scrollHeight - innerHeight);
    scrollTo({ top: 0, behavior: 'instant' });
    document.activeElement?.blur();
    body.classList.add('take-running');
    countdown.hidden = false;
    countdown.textContent = '3';
    running = true;
    started = previousTime = performance.now();
    setState('countdown', 'Starting in 3 seconds');
    frame = requestAnimationFrame(tick);
  }
  preview.addEventListener('click', () => { recorder = null; start(); });
  choose.addEventListener('click', async () => {
    selecting = true;
    controls();
    try {
      folder = await window.showDirectoryPicker({ id: 'morph-demo-output', mode: 'readwrite' });
      status.textContent = 'Output: ' + folder.name + '. Ready to record the entire screen.';
    } catch (error) { status.textContent = 'Output folder not selected. ' + error.message; }
    finally { selecting = false; controls(); }
  });
  record.addEventListener('click', async () => {
    if (!folder || running || finishing || reduced.matches) return;
    selecting = true;
    cancelled = false;
    controls();
    try {
      stream = await navigator.mediaDevices.getDisplayMedia({
        video: { displaySurface: 'monitor', frameRate: { ideal: 60, max: 60 } },
        audio: false, preferCurrentTab: false, surfaceSwitching: 'exclude', monitorTypeSurfaces: 'include'
      });
      if (cancelled) throw new Error('Capture selection cancelled.');
      const track = stream.getVideoTracks()[0];
      const settings = track.getSettings();
      if (settings.displaySurface !== 'monitor') throw new Error('Choose Entire screen so the real taskbar is included.');
      if (!settings.frameRate || settings.frameRate < 59) throw new Error('60 fps capture is unavailable on this display.');
      const mimeType = ['video/webm;codecs=vp9', 'video/webm;codecs=vp8'].find(type => MediaRecorder.isTypeSupported(type));
      if (!mimeType) throw new Error('WebM recording is unavailable in this browser.');
      captureInfo = { width: settings.width, height: settings.height, frameRate: settings.frameRate,
        displaySurface: settings.displaySurface, mimeType, route, durationSeconds: 32 };
      recorder = new MediaRecorder(stream, { mimeType, videoBitsPerSecond: 20000000 });
      recorder.addEventListener('dataavailable', event => { if (event.data.size) chunks.push(event.data); });
      recorder.addEventListener('error', () => abort('Recorder error. Take discarded.'));
      recorder.addEventListener('stop', async () => {
        stopTracks();
        try {
          if (cancelled) { setState('cancelled', cancelReason + ' Recording was not saved.'); return; }
          const stamp = new Date().toISOString().replace(/[:.]/g, '-');
          const base = 'demo-source-' + stamp;
          const blob = new Blob(chunks, { type: mimeType });
          const file = await folder.getFileHandle(base + '.webm', { create: true });
          const writer = await file.createWritable();
          await writer.write(blob);
          await writer.close();
          const info = await folder.getFileHandle(base + '.json', { create: true });
          const infoWriter = await info.createWritable();
          await infoWriter.write(JSON.stringify({ ...captureInfo, bytes: blob.size,
            measuredDurationSeconds: (captureStopped - captureStarted) / 1000,
            maxAnimationGapMs: maxGap, verified: false }, null, 2));
          await infoWriter.close();
          setState('saved', 'Source saved: ' + base + '.webm / Encoding and visual review still required.');
        } catch (error) { setState('error', 'Save failed: ' + error.message); }
        finally { chunks = []; recorder = null; finishing = false; body.classList.remove('take-running'); controls(); }
      });
      track.addEventListener('ended', () => abort('Screen sharing ended. Take discarded.'));
      selecting = false;
      if (document.hidden) throw new Error('Return to this page before starting the recording.');
      start();
    } catch (error) {
      stopTracks();
      recorder = null;
      selecting = false;
      const message = error.name === 'NotAllowedError'
        ? 'Screen capture was not allowed. Click Record entire screen, select Entire screen, click its thumbnail, then Share.'
        : error.message;
      setState('error', message);
    }
  });
  addEventListener('keydown', event => {
    if (event.code === 'Escape') { event.preventDefault(); abort(); return; }
    if (running && ['Space','ArrowUp','ArrowDown','PageUp','PageDown','Home','End'].includes(event.code)) {
      event.preventDefault(); abort();
    }
  });
  addEventListener('resize', () => abort('Window resized. Start a new take.'));
  document.addEventListener('visibilitychange', () => { if (document.hidden) abort('Tab hidden. Start a new take.'); });
  const preventManualScroll = event => { if (running) event.preventDefault(); };
  addEventListener('wheel', preventManualScroll, { passive: false });
  addEventListener('touchmove', preventManualScroll, { passive: false });
  addEventListener('scroll', () => { if (running && Math.abs(scrollY - position) > 2) abort('Page position changed outside the demo. Start a new take.'); }, { passive: true });
  reduced.addEventListener('change', () => { abort('Motion preference changed.'); controls(); });
  panel.hidden = false;
  setState('ready', reduced.matches ? 'Reduced motion is enabled. Automatic demo is disabled.' :
    supported ? 'Preview the 32-second route, or choose an output folder and record Entire screen.' :
      'Preview available. Recording requires desktop Chrome or Edge with screen capture and folder access.');
})();
