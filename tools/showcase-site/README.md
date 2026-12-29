# Morph Field Guide

Open index.html in your browser. This page is entirely offline and contains
eleven detailed scenes for observing Adaptive Taskbar Morph color changes.

- Start showcase: continuous scroll at 64 CSS pixels per second.
- Speed: Slow (36), Normal (64), Fast (110).
- Space: pause or resume at the current position (outside focused controls).
- Left / Right: smoothly navigate between scenes. Restart: return to the top.
- Wheel, touch, scrollbar, page navigation keys, resize or a hidden tab stop
  autoplay so it does not fight manual navigation.
- Autoplay stops at the end. Restart is explicit.
- Reduced-motion preference disables autoplay; manual navigation remains.
- Add ?autoplay=1 to start automatically when reduced motion is not requested.

## Verification

Run node tools/test-showcase-motion.cjs from the repository root. The test
executes the page's actual inline script with a deterministic DOM and clock.
Run tools/test-showcase-site.ps1 for the offline scene/control contract.

The old page fails the immediate continuous-motion regression. Both checks
pass with the new page. Browser rendering and live taskbar response remain
unverified because the available browser tool blocks local file navigation.
Before recording, visually check all scenes at desktop and narrow widths,
and observe the real taskbar while scrolling. No mod settings are changed by
this page.

## Short recording route

Open index.html?demo=short in desktop Chrome or Edge. Use Preview to inspect
news, shop and music before recording. Choose output folder should point to
the repository's .local/short-demo directory. Then Record entire screen opens
the browser's display chooser: select the monitor containing the browser and
the real taskbar. A tab or window is rejected because it omits the taskbar.

After sharing permission, the page counts down for 3 seconds, records a 1-second
initial frame, scrolls for 30 seconds and holds the final frame for 1 second.
Controls stay hidden until capture stops. Escape, resize, hidden tab or an
unexpected page-position change cancels the take and preserves its reason.
Wheel/touch scrolling is blocked during the take. Frame gaps are measured for
quality review but do not discard a recording, including encoder startup load.
Reduced motion disables both automatic preview and recording.

Source files use unique demo-source-TIMESTAMP.webm names plus capture metadata.
Recording requests 60 fps and validates reported capture settings, but source
frame timestamps and rendered motion still require independent verification.
No upload is performed. The screen stream is stopped after each take or error.
Encoding, cover selection and live visual review are still required.

Use the full browser address, not a Windows filename containing a question mark:

    file:///<path-to-repo>/tools/showcase-site/index.html?demo=short

Validation: node tools/test-short-demo.cjs executes the actual short controller
with deterministic time and mocked browser media APIs. It does not record or
verify the real desktop. Existing normal-mode motion tests also remain valid.

Encoding: python tools/encode-short-demo.py PATH_TO_SOURCE.webm --ffmpeg PATH_TO_FFMPEG.exe
The source must have its sibling recording metadata JSON. Results stay beside
the source: demo-short.mp4, demo-poster.png, demo-poster-800.png and an encoding
report. The default poster timestamp is 18 seconds; --poster-time adjusts it
after visual inspection. Existing output is preserved; use a fresh take folder
for another encode. The encoder requires independently decoded 59+ fps average
and no frame gap above 100 ms, and never speeds up the video to fit the duration.
The expected final video has 1920 frames and lasts 32 seconds. Visual acceptance
is explicitly pending in the report until the real result has been reviewed.
