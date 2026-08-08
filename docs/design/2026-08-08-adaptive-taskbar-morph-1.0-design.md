# Adaptive Taskbar Morph 1.0 Design

**Status:** Approved in product discussion on 2026-08-08  
**Scope:** Design only; no implementation, publication, push, PR, or release approval  
**Primary language:** English, with Russian metadata and settings localization

## 1. Product definition

Adaptive Taskbar Morph is a standalone Windows 11 Windhawk mod. It changes the
taskbar background in response to the visible state and colors of each monitor
without requiring Taskbar Styler or handwritten XAML.

The product combines four capabilities in one mod:

1. independent Desktop, Windowed, and Maximized scenes per monitor;
2. ready-made visual modes and presets;
3. a spatial adaptive gradient derived from the actual displayed image;
4. smooth, reversible transitions with fail-safe conflict handling.

The mod is the sole owner of the properties it changes. It does not depend on
another taskbar customization mod and does not silently compete with one.

## 2. Product goals

- Install and operate as one Windhawk mod.
- Make the default result immediately visible and understandable.
- Preserve the current Adaptive Morph identity.
- Support users who want adaptive color without custom geometry.
- Keep the main settings compact.
- Remain idle when no adaptive background, adaptive line, or transparent-mode
  foreground needs sampling.
- Restore the exact pre-Morph taskbar state on unload or failure.
- Treat runtime and pixel verification as release requirements.

## 3. Non-goals for 1.0

- Required Taskbar Styler integration.
- Publishing Adaptive Taskbar Palette as a companion.
- User-authored XAML or theme rules.
- A separate Fullscreen scene.
- HDR-native capture and tone mapping.
- User-facing controls for sampling geometry, filters, EMA, hysteresis, or
  capture frequency.
- Changing taskbar height, placement, icon size, or auto-hide behavior.
- Claiming compatibility with another taskbar background writer without a
  verified ownership contract.

## 4. Scene model

Scene state is resolved independently for every taskbar monitor.

| Scene | Definition |
| --- | --- |
| Desktop | No eligible visible, non-minimized window remains on the monitor. |
| Windowed | At least one eligible normal window remains and none is maximized. |
| Maximized | At least one eligible maximized window remains. |

Maximized has priority over Windowed. Excluded applications do not participate
in scene classification or palette selection. An excluded window is treated as
if it does not exist; the remaining eligible windows determine the scene.

Fullscreen windows are ignored by default. Advanced settings may treat them as
Maximized. Fullscreen does not become a fourth scene in 1.0.

Peek and Win+Tab temporarily resolve to Desktop. Win+D reaches Desktop through
window state events and a delayed reconciliation. Rapid event bursts are
coalesced before final scene application.

## 5. Visual modes

### 5.1 Capsules

Morph supplies frosted capsule surfaces around the taskbar button group and
system tray. It does not change icon size, button behavior, clock content,
hover behavior, or hit testing.

### 5.2 Full bar

Morph supplies a full-width surface within the existing taskbar bounds. The
surface supports static color or the adaptive left/center/right gradient.

### 5.3 Adaptive Color Only

Morph preserves the native Windows taskbar geometry, including dimensions,
margins, and corner radius, and changes only the background plus the unified
foreground when required for contrast.

This is a first-class visual mode and preset, not an Advanced-only option.

### 5.4 Transparent

Transparent removes only the taskbar background. Icons, labels, Start, clock,
system tray, hover states, hit testing, taskbar dimensions, and auto-hide
behavior remain operational.

### 5.5 Windows default

Windows default restores the exact local values, bindings, and brushes captured
before Morph first changed the taskbar. It does not hard-code a Microsoft color
or geometry and does not mean "use another mod's live output."

## 6. Presets

Five presets are exposed.

| Preset | Desktop | Windowed | Maximized |
| --- | --- | --- | --- |
| Adaptive Morph | Capsules | Capsules | Adaptive Full bar |
| Adaptive Color Only | Adaptive Color Only | Adaptive Color Only | Adaptive Color Only |
| Minimal | Transparent | Transparent | Adaptive Full bar |
| Always Capsules | Capsules | Capsules | Capsules |
| Always Full bar | Adaptive Full bar | Adaptive Full bar | Adaptive Full bar |

Adaptive Morph is the default. Each scene can override its preset mapping with
Capsules, Full bar, Adaptive Color Only, Transparent, or Windows default.

## 7. Adaptive palette sources

Palette input is based on the real composed monitor image rather than an image
file or only the foreground window.

### Desktop

Sample the actual displayed desktop composition for that monitor. This must
work with ordinary wallpapers, spanning layouts, slideshows, and live wallpaper
software without needing to locate the source wallpaper file.

### Windowed

Sample the visible composition above the taskbar. All visible windows and the
exposed desktop contribute according to their actual spatial presence.

### Maximized

Use the lower image region above the taskbar as the primary source. If the
lower region is invalid or low-information because of capture failure,
protected content, or black video bars, include a broader window region. A
legitimate stable solid color remains valid; low information alone is not an
error unless capture diagnostics also indicate an unusable result.

The taskbar itself is excluded from capture. Every monitor has an independent
capture buffer, palette history, validity state, and fallback timer.

## 8. Spatial palette algorithm

### 8.1 Sampling

The capture region is divided horizontally into left, center, and right zones.
Each zone uses a sparse, evenly distributed pixel grid rather than a continuous
full-resolution scan. The implementation may use more internal subregions, but
the public result is exactly three ordered spatial colors.

### 8.2 Robust reduction

For each zone:

1. convert samples to a linear or perceptually uniform working space;
2. reject invalid pixels and extreme luminance outliers;
3. suppress small isolated color populations that do not represent the zone;
4. compute a trimmed mean for the remaining population;
5. clamp unsafe luminance and chroma.

The three outputs retain their left-to-right relationship. They are not reduced
to one common base color. If neighboring colors are perceptually extreme, a
cohesion pass moves them toward their shared perceptual midpoint without
reordering them or making them identical.

K-means, median-cut quantization, and unrestricted dominant-color selection are
not used in the 1.0 live path. They add cluster instability and do not preserve
the spatial mapping as directly as robust regional reduction.

### 8.3 Profiles

The main setting exposes:

- Subtle;
- Balanced;
- Vibrant.

Balanced is the default and retains the current public strength target of 65%.
Subtle reduces chroma, contrast, and temporal responsiveness. Vibrant increases
them while remaining subject to contrast and cohesion constraints. Exact
coefficients are internal constants validated with the same scene corpus; they
are not user-facing sliders.

### 8.4 Temporal stability

The palette is temporally smoothed per monitor. A perceptual hysteresis threshold
prevents small changes from starting an animation. A new target retargets the
current animation from its actual intermediate colors rather than restarting
from the previous endpoint.

The initial sampling interval is 1000 ms while at least one adaptive consumer is
visible. Adaptive consumers are an adaptive Full bar, Adaptive Color Only, an
Adaptive or Adaptive glow top line, and the automatic foreground used with a
Transparent background. Window, scene, settings, and foreground events may
request an earlier debounced sample. The worker waits indefinitely when no
adaptive consumer needs input.

### 8.5 Capture failure

On capture failure or an unusable protected/black result:

1. preserve the last valid per-monitor palette for a 3000 ms grace period;
2. if failure continues, animate to the neutral fallback;
3. when valid capture returns, animate from the displayed fallback or retained
   state to the new palette.

The fallback is deterministic and configurable in Advanced settings. Repeated
invalid frames do not continuously restart the fallback animation.

## 9. Foreground and contrast

Morph automatically chooses one unified light or dark foreground for each
monitor taskbar. It does not assign different foregrounds to gradient zones.

The contrast input depends on the active mode:

- Capsules use the rendered capsule and surrounding background colors;
- Full bar and Adaptive Color Only use their three rendered gradient stops or
  static fill;
- Transparent uses the actual composed image behind the taskbar and therefore
  remains an adaptive sampling consumer;
- Windows default restores the captured foreground and performs no automatic
  recoloring.

The selected foreground must satisfy the worst of the three gradient stops:

- at least 4.5:1 for text such as the clock and labels;
- at least 3:1 for graphical controls and icons.

If neither light nor dark foreground satisfies all stops, Morph adjusts the
background luminance and chroma until one does. Foreground selection uses
hysteresis so borderline palettes do not alternate between light and dark.

Morph captures and restores every foreground-related property it changes. This
expanded ownership is one reason Taskbar Styler and other foreground writers are
treated as conflicts in 1.0.

## 10. Top separator line

The top line is rendered inside the taskbar XAML surface. It is not a separate
HWND and cannot extend into application bounds or intercept input.

The main setting offers:

- Neutral hairline — default, 1 px, low-opacity neutral foreground;
- Adaptive hairline — 1 px, follows the three palette stops;
- Adaptive glow — 1 px adaptive line plus a restrained internal glow;
- None.

One global choice appears in the main settings. Advanced settings can override
the choice for Desktop, Windowed, and Maximized independently.

Windows default suppresses every Morph-created line regardless of the global or
per-scene line setting. Exact restoration has priority over decoration.

The line follows the taskbar's existing visibility and clipping, including
auto-hide. Morph does not create, resize, or reserve screen space for it.

## 11. Animation behavior

The default animation policy is Follow Windows.

- When Windows animations are enabled, scene, background, gradient, foreground,
  and line transitions use one coordinated transition timeline.
- When Windows animations are disabled, changes apply immediately.
- Advanced settings may select Always or Off.
- The initial transition duration remains 260 ms.
- Retargeting begins from the currently rendered state.
- Morph never animates taskbar placement, height, auto-hide geometry, or icon
  layout.

## 12. Settings information architecture

### Main settings

1. Preset
2. Desktop scene override
3. Windowed scene override
4. Maximized scene override
5. Adaptive profile
6. Top line
7. Animation policy

Defaults:

- Preset: Adaptive Morph
- Scene overrides: Use preset
- Adaptive profile: Balanced
- Top line: Neutral hairline
- Animation: Follow Windows

### Advanced settings

- Capsule appearance: tint `#303238`, tint opacity 18%, blur 20, corner radius
  10, top inset 0, and bottom inset 4
- Full-bar color mode: Adaptive or Static
- Static full-bar color
- Full-bar corner radius and insets, default 0
- Neutral fallback color `#101218`
- Fullscreen behavior: Ignore or Use Maximized
- Excluded process names, full paths, or application IDs
- Per-scene top-line overrides
- Transition duration, default 260 ms
- Capture grace period, default 3000 ms
- Diagnostic foreground override: Automatic, Light, or Dark
- Debug logging, default Off

Sampling zones, pixel grids, robust-reduction thresholds, profile coefficients,
EMA parameters, hysteresis thresholds, and polling frequency are not exposed.

All metadata, descriptions, setting names, choices, and validation messages have
English source text and Russian localization.

## 13. Component boundaries

The single public `.wh.cpp` keeps the Windhawk submission model, but internal
logic is divided into clear units.

| Component | Responsibility | Must not own |
| --- | --- | --- |
| WindowTracker | Eligible windows and per-monitor registry | XAML or palette math |
| SceneResolver | Desktop/Windowed/Maximized resolution | Window enumeration policy or rendering |
| PresetResolver | Preset plus override to visual mode | Capture or XAML mutation |
| CaptureService | Pixel acquisition and capture validity | Scene or visual mode decisions |
| PaletteEngine | Robust spatial colors, profiles, temporal state | XAML elements |
| ContrastController | Unified foreground and background safety | Window tracking |
| TaskbarSurfaceController | Capture, apply, and restore properties | Capture and scene policy |
| TransitionController | Coordinated animation and retargeting | Source selection |
| ConflictDetector | Known module and XAML consumer conflicts | Best-effort coexistence |
| Diagnostics | Counters and decision reasons | Product decisions |

Pure scene, preset, palette, contrast, and transition math must remain testable
without loading Explorer.

## 14. Property ownership contract

Morph owns only the properties required by its active mode.

- On Morph-created surfaces: Background/Fill, Opacity, Margin, CornerRadius,
  clipping, line rendering, and hit-test visibility.
- On enumerated native foreground elements: only the explicit Foreground,
  Fill, or brush properties required for unified light/dark foreground.
- In Adaptive Color Only: background and necessary foreground properties, but
  not dimensions, margins, or corner radius.

Morph never owns taskbar height, screen edge, monitor work area, icon size,
button layout, placement, or auto-hide policy.

Before the first write, Morph captures the exact local value, binding state,
brush object, opacity, margin, corner radius, and relevant foreground value.
Restoration is idempotent and runs when:

- the mode returns to Windows default;
- a conflict is detected;
- settings disable ownership of a property;
- initialization partially fails;
- the mod unloads.

If applying a group of properties fails, already-applied properties in that
group are restored before Morph reports failure.

## 15. Conflict policy

Version 1.0 uses fail-safe conflict handling. Known conflicts include:

- Windows 11 Taskbar Styler;
- Dynamic Taskbar Transparency;
- TranslucentTB;
- Taskbar Background Helper;
- ExplorerBlurMica or another XAML Diagnostics consumer;
- any detected writer that repeatedly changes a Morph-owned background or
  foreground property.

When a conflict is detected, Morph:

1. stops sampling and animation;
2. restores captured taskbar properties;
3. performs no further visual writes;
4. records the conflicting component and property in diagnostics;
5. resumes only after a settings reload or module lifecycle event confirms the
   conflict is gone.

There is no "force coexistence" option in the main settings. Optional Taskbar
Styler compatibility is a post-1.0 project requiring its own ownership contract
and runtime verification in both load orders.

## 16. Diagnostics

Diagnostics expose enough evidence to explain behavior without logging every
frame by default.

Per monitor, diagnostics record:

- current scene and resolved visual mode;
- palette source region and last valid sample age;
- three current palette stops;
- selected light/dark foreground;
- worker sleeping or active state;
- fallback state and reason;
- current conflict and property owner;
- capture checks, accepted changes, failures, total time, and maximum time.

Debug logging is off in production. Release verification records the exact
loaded module path, version, and SHA-256.

## 17. ModReadme and repository documentation

The embedded ModReadme contains:

1. one real primary demonstration;
2. a concise Desktop/Windowed/Maximized explanation;
3. a visual-mode summary;
4. preset-based quick start;
5. a conflict warning;
6. a link to full GitHub documentation;
7. a compact Russian section or equivalent localization.

Embedded images use only domains supported by Windhawk ModReadme. The GitHub
README includes real runtime images, preset and scene tables, performance model,
limitations, compatibility, verification status, and developer installation.
It does not promise unverified behavior.

## 18. Verification matrix

### Functional matrix

- Three scenes on every supported monitor.
- All visual modes and five presets.
- Scene overrides and settings reload.
- Three adaptive profiles.
- Four top-line choices and per-scene overrides.
- Automatic light/dark foreground.
- Exclusions and both fullscreen policies.
- Immediate transitions with Windows animations disabled.

### Event matrix

- Window create, show, hide, minimize, restore, maximize, move, and close.
- Foreground changes and rapid switching.
- Moving windows between monitors.
- Win+D, Peek, Win+Tab, and fullscreen entry/exit.
- Explorer restart and mod unload.

### Image matrix

- Cool, warm, mixed, dark, light, and solid content.
- Spatially distinct left/center/right content.
- Video, motion, and black bars.
- Protected or failed capture.
- Ordinary, spanning, slideshow, and live desktop backgrounds.
- Pixel verification of palette and foreground contrast.

### Environment matrix

- At least two physical monitors.
- Mixed resolution and DPI.
- Primary and secondary taskbars.
- Auto-hide.
- Light and dark Windows themes.
- SDR; HDR behavior documented as a limitation until HDR-native capture exists.
- Each explicitly supported Windows 11 build.

### Performance matrix

- Worker waits indefinitely outside adaptive modes.
- Active sampling respects the 1000 ms interval except debounced events.
- No permanent window-enumeration loop.
- CPU, private bytes, working set, handles, threads, and GDI before and after
  idle, rapid switching, and prolonged dynamic content.
- Debug logging disabled during normal measurements.

### Restoration and conflict matrix

- Every known conflict tested independently.
- Both clean startup and conflict-arrival-after-start tested.
- No visual writes while fail-safe is active.
- Exact restoration after every mode and failure path.
- Production build and loaded DLL SHA-256 match.

Results are labeled separately as logic-tested, build-tested, runtime-tested,
pixel-tested, performance-tested, or not yet tested.

## 19. Repository and Git strategy

The existing history remains intact. The current local 1.0.0 commit is treated
as a technical baseline, not a verified public release.

Repository structure:

- `mods/` — the official single-file Windhawk mod;
- `assets/` — real release captures only;
- `docs/` — design, architecture, compatibility, and verification;
- `tests/` — pure logic tests;
- `tools/` — build, validation, runtime, pixel, and performance checks;
- `README.md`, `README.ru.md`, `CHANGELOG.md`, `LICENSE`, and contribution files.

Generated binaries, `.local/`, raw frames, registry exports, logs, backups,
personal shortcuts, and temporary files such as `-e` and `Variable` do not
belong in version control.

Adaptive Taskbar Palette remains preserved as an unpublished experiment. Its
work moves to a separate experimental branch only after its complete file set
and evidence are inventoried. It is not part of the standalone 1.0 release.

No commit, tag, push, public repository creation, or pull request is authorized
by this design approval.

## 20. Version boundary

### 1.0

- Standalone Morph.
- Three per-monitor scenes.
- Five presets.
- Capsules, Full bar, Adaptive Color Only, Transparent, and Windows default.
- Robust spatial gradient with three profiles.
- Automatic unified foreground.
- Four top-line choices.
- System-aware animation.
- Fail-safe conflict handling.
- Complete release-verification evidence.

### 1.1 and later

- HDR-native capture and tone mapping.
- More specialized video handling if the 1.0 fallback is insufficient.
- Additional palette sources only when they solve a demonstrated case.
- Optional Taskbar Styler integration under a tested ownership contract.
- Possible continuation of Adaptive Taskbar Palette as a separate experiment.

Implementation begins only after this document is reviewed by the user and a
separate implementation plan is prepared and approved.
