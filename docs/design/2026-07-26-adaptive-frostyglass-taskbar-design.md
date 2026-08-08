# Adaptive FrostyGlass Taskbar — Design

## Status

Approved in conversation on 2026-07-26.

This document refines the visual states and rendering architecture from
`2026-07-26-morphing-frostyglass-taskbar-design.md`. Where the documents differ,
this document defines the intended behavior for version 0.3.

## Goal

Create a taskbar with two visually distinct modes:

- a transparent FrostyGlass center pill and system-tray pill when no qualifying
  maximized window exists on the monitor;
- a flat, edge-to-edge glass strip when a qualifying maximized window exists,
  with a restrained horizontal color gradient derived from the lower edge of
  the most recently active maximized window.

The taskbar content, alignment, icon sizes, clock, and tray controls remain
untouched.

## Non-goals

- Capturing or reproducing the full window image behind the taskbar.
- Per-frame video capture.
- Styling Start, Search, Quick Settings, notification flyouts, or context menus.
- Moving taskbar content or changing Windows taskbar layout settings.
- Supporting another taskbar styling mod that owns the same XAML properties.

## Visual States

### Desktop: two FrostyGlass pills

The full-width background is completely transparent. Only these two surfaces
are visible:

- `Taskbar.TaskbarFrame > Grid#RootGrid`;
- `Grid#SystemTrayFrameGrid`.

Both surfaces use the same neutral FrostyGlass treatment:

- real backdrop blur;
- a restrained neutral tint;
- a subtle low-contrast border;
- the original FrostyGlass bottom inset, without an extra top inset;
- clearly rounded pill corners;
- no opacity change on the containers that own icons or text.

Wallpaper must remain fully visible outside the two pills. The visual should be
noticeable on both dark and bright wallpaper without becoming an opaque gray
rectangle.

Initial tuning target:

- blur amount: `20`;
- tint: `#303238` at `18%`;
- top inset: `0`;
- bottom inset: `4`;
- corner radius: `10`;
- border thickness: `1`;
- border alpha: no more than `24%`.

These are defaults, not hard-coded requirements; existing settings remain
available for user tuning.

### Maximized: adaptive edge-to-edge strip

The center and tray pill brushes crossfade to zero opacity. A single full-width
surface becomes visible:

- horizontal extent: exactly the monitor taskbar width;
- vertical extent: the full taskbar background area;
- outer margins: `0`;
- corner radius and rectangle radii: `0`;
- native background stroke: hidden;
- no top hairline or rounded end caps.

The strip combines:

1. backdrop blur;
2. a low-opacity neutral dark veil for icon contrast;
3. a horizontal three-stop gradient sampled from the active window.

Initial tuning target:

- blur amount: `24`;
- adaptive gradient opacity: `32%`;
- neutral dark veil: `#101218` at `10%`;
- transition duration: `260 ms`.

The adaptive gradient must remain visibly colored while preserving legibility
of white taskbar icons and text.

## Adaptive Color Source

### Window selection

`WindowStateTracker` continues to maintain the set of qualifying maximized
windows per monitor. It additionally stores the most recently foreground
qualifying maximized window for each monitor.

If a non-maximized window temporarily becomes foreground while a maximized
window still defines the taskbar state, the last valid maximized window remains
the color source. When that window disappears, the tracker selects the next
most recently active qualifying maximized window on the monitor.

### Sampling

While an adaptive strip is visible, a single worker samples the chosen source
at approximately `4 Hz`:

- one small region near the left side of the window's lower edge;
- one region near the center;
- one region near the right side.

Each region is reduced immediately to one average RGB color. Captured pixels
are transient and are never written to disk or retained after averaging.

Sampling uses bounded screen regions immediately above the taskbar only while
the selected maximized window is foreground and covers those regions. If
another window is foreground, the last valid maximized-window sample is kept;
the sampler does not accidentally derive the gradient from the overlapping
window.

Sampling pauses when:

- no monitor displays the maximized state;
- Explorer is unloading the mod;
- the source window is invalid, hidden, minimized, or no longer belongs to the
  monitored taskbar state;
- Peek or another supported shell mode temporarily forces the desktop state.

The sampler never runs at display frame rate.

### Color normalization

Before a sample reaches the UI thread:

- failed capture calls and invalid source geometry are rejected;
- luminance is constrained to a safe minimum and maximum, so legitimate black
  content produces dark glass rather than an opaque black bar;
- extreme saturation is reduced rather than clipped to gray;
- each channel is smoothed with an exponential moving average;
- a large change caused by switching windows uses a faster smoothing factor
  than normal within-window content changes.

The output is a left, center, and right color triplet plus a generation number.
Stale generations are ignored by the UI thread.

## Rendering Architecture

`MorphingGlassBrush` gains an optional adaptive-gradient mode. Its composition
effect graph uses:

- `BackdropBrush` as the Gaussian blur source;
- a neutral flood layer;
- a `CompositionLinearGradientBrush` with three color stops;
- composite stages that place the gradient and veil above the blurred
  backdrop.

Desktop pill brushes use the same blur backend without adaptive gradient stops.
No screenshot or bitmap becomes a XAML element.

`TaskbarVisualState` stores:

- weak references to the two pill containers and full-width background targets;
- all original XAML properties required for restoration;
- the adaptive gradient brush and its three stops;
- the last applied sample generation;
- the monitor and selected maximized source window.

The worker never touches XAML or Composition objects. It posts normalized color
triplets to the corresponding taskbar dispatcher. Brush-stop updates occur only
on that dispatcher.

## Transitions

Maximize:

- full-width strip opacity animates from `0` to `1`;
- pill background and border brush opacity animate from `1` to `0`;
- geometry does not move;
- the first valid adaptive sample blends from the neutral strip instead of
  appearing abruptly.

Restore or Show Desktop:

- full-width strip opacity animates from `1` to `0`;
- both pill backgrounds and borders animate from `0` to `1`;
- adaptive sampling stops after no monitor requires it.

Rapid state reversals continue from current opacity values. Color updates do
not restart the state transition.

## Failure Handling

- A failed or unsupported capture keeps the last valid sample briefly, then
  eases toward the neutral maximized strip.
- Protected video, black frames, missing window surfaces, and transient capture
  errors must not turn the taskbar black or opaque.
- Missing adaptive Composition APIs disable only the gradient; blur and the
  neutral veil remain active.
- Missing private XAML elements disable styling only for the affected taskbar.
- Exceptions are contained at worker, dispatcher, and WinRT boundaries.

## Resource and Privacy Limits

- One sampler worker serves all monitors.
- Maximum target rate is `4 Hz` per monitor with an adaptive strip.
- Sample regions are small and bounded.
- No frame, pixel buffer, window title, application content, or sampled history
  is persisted.
- The worker sleeps when adaptive rendering is unnecessary.
- Explorer unload must join or stop the worker before visual state is released.

## Restoration

Every changed property has a matching restoration path, including:

- pill backgrounds, borders, margins, radii, and border thicknesses;
- full-width fill, visibility, opacity, rectangle radii, and margin;
- native parent-grid background;
- native `BackgroundStroke` opacity;
- native fallback composition state.

Disabling or unloading the mod must return the taskbar to its pre-mod state
without restarting Explorer.

## Verification

### Local checks

- Pure color tests cover averaging, invalid-frame detection, luminance and
  saturation constraints, exponential smoothing, and generation ordering.
- Lifecycle checks verify that every newly owned property is restored.
- Strict Clang warnings and full x64 DLL linking must pass.

### Live visual matrix

Capture paired screenshots for:

- desktop on dark and bright wallpaper;
- a dark maximized window;
- a bright maximized window;
- a strongly colored maximized window;
- video or animated content;
- rapid switching between differently colored maximized windows;
- restore, Show Desktop, Peek, and mod unload.

For each case verify:

- exactly two pills in desktop state;
- transparent wallpaper outside the pills;
- a truly edge-to-edge flat strip in maximized state;
- no top hairline, dark end caps, or rounded full-width corners;
- readable icons, clock, and tray text;
- smooth color motion without flashing;
- no movement of taskbar content.

### Runtime limits

Observe `explorer.exe` during a five-minute animated-content test:

- no unbounded CPU growth;
- no increasing handle or memory trend;
- no capture loop while the desktop state is active;
- no Explorer crash during enable, disable, or unload.

## Delivery

Version 0.3 is ready only after:

- local checks and DLL link pass;
- the installed DLL is confirmed loaded in `explorer.exe`;
- desktop and maximized screenshots match the approved states;
- adaptive color behavior is observed on at least three visually different
  windows;
- unload restoration is visually confirmed.
