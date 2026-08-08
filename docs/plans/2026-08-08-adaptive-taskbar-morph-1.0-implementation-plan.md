# Adaptive Taskbar Morph 1.0 Implementation Plan

**Design source:** `docs/superpowers/specs/2026-08-08-adaptive-taskbar-morph-1.0-design.md`  
**Plan status:** Ready for user review; implementation not started  
**Public target:** `mods/adaptive-taskbar-morph.wh.cpp`  
**Execution model:** Small AGY implementation runs, followed by independent Codex review and verification  
**Prohibited without separate approval:** commit, tag, push, public repository creation, PR, catalog submission, release installation

## 1. Execution rules

1. Work only in `<repo-root>`.
2. Invoke `antigravity-integration` through the shared bridge in agentic mode.
3. Omit `--model`; AGY must use its configured model.
4. Give AGY one bounded implementation slice at a time.
5. After every AGY run, Codex must inspect:
   - `git status --short --branch`;
   - `git diff --stat` and the full relevant diff;
   - every created or deleted file;
   - the exact source around changed symbols.
6. Codex runs the relevant logic tests, syntax checks, production build, and
   runtime checks independently. AGY's completion text is never accepted as
   proof.
7. If a slice fails verification, continue the same AGY conversation with a
   narrow correction request or fix a trivial issue in Codex, then repeat the
   full review.
8. Do not mix Palette companion work with standalone Morph work.
9. Do not create a commit until the user approves the exact staged file list and
   commit purpose.

## 2. Pre-implementation repository gate

This gate happens before the first AGY edit.

### 2.1 Inventory the dirty state

Record paths, sizes, and SHA-256 for:

- `mods/adaptive-taskbar-palette.wh.cpp`;
- `docs/adaptive-taskbar-palette/`;
- `styler-configs/`;
- Palette tests and tools;
- modified `tools/check-powershell-syntax.ps1`;
- modified legacy design document;
- untracked `-e` and `Variable`.

Do not delete, move, stash, or commit these files during inventory.

### 2.2 Agree on history isolation

Before implementation, present two exact file lists for approval:

- standalone Morph implementation branch content;
- preserved Palette experiment content.

Recommended history shape:

- keep `master` at the existing technical baseline;
- use `codex/adaptive-taskbar-morph-1.0` for approved standalone work;
- later preserve Palette on `experiment/adaptive-taskbar-palette` in a separate
  user-approved commit.

No branch or commit is created by this plan itself.

### 2.3 Establish fresh baseline evidence

Run before code changes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test-adaptive-logic.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\check-powershell-syntax.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\build-adaptive.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\validate-public-mod.ps1
```

Capture output, artifact SHA-256, compiler version, Windhawk version, Windows
build, current loaded module, and current `git status`.

## 3. Slice 1 — lock the product contracts in pure tests

### Files

- Modify `tests/adaptive-taskbar-morph-logic-tests.cpp`
- Add `tests/adaptive-taskbar-morph-palette-tests.cpp`
- Add `tests/adaptive-taskbar-morph-contrast-tests.cpp`
- Modify `tools/test-adaptive-logic.ps1`
- Modify `mods/adaptive-taskbar-morph.wh.cpp` only enough to expose pure types
  under `ADAPTIVE_TASKBAR_MORPH_LOGIC_TEST`

### Tests first

Add failing contracts for:

- new `Preset::AdaptiveColorOnly`;
- new `VisualMode::AdaptiveColorOnly`;
- Minimal = Transparent / Transparent / FullBar;
- five preset mappings across all three scenes;
- all explicit scene overrides;
- `AdaptiveProfile::{Subtle,Balanced,Vibrant}`;
- `TopLineStyle::{Neutral,Adaptive,AdaptiveGlow,None}`;
- `AnimationPolicy::{FollowWindows,Always,Off}`;
- excluded windows being absent from scene inputs;
- fullscreen defaulting to ignored;
- pure `UsesAdaptiveInput` behavior for background, line, and Transparent
  foreground.

Change `tools/test-adaptive-logic.ps1` to discover and compile every
`tests/adaptive-taskbar-morph-*-tests.cpp` file separately with `-Werror`, then
run each executable and fail on the first non-zero exit.

### Implementation

Extend the pure namespace near the top of
`mods/adaptive-taskbar-morph.wh.cpp` with the new enums and resolvers. Keep the
logic independent from WinRT and Explorer.

### Verification

- New tests fail before implementation for the expected missing contracts.
- All pure tests pass after implementation.
- Production source still compiles.
- Existing preset and class-name safety tests remain intact.

### Proposed commit boundary

`test: define Adaptive Taskbar Morph 1.0 contracts`

## 4. Slice 2 — settings schema and migration-safe parsing

### Files

- Modify `mods/adaptive-taskbar-morph.wh.cpp`
- Modify `tests/adaptive-taskbar-morph-logic-tests.cpp`
- Modify `tools/validate-public-mod.ps1`
- Modify `tools/install-adaptive-local.ps1`

### Tests first

Add pure parsing/default tests for:

- five presets and five scene modes;
- Balanced as the adaptive profile default;
- Neutral as the line default;
- Follow Windows as the animation default;
- 260 ms transition duration;
- 3000 ms capture grace period;
- fullscreen Ignore;
- Automatic foreground;
- invalid values falling back to documented defaults;
- legacy settings mapping safely to the nearest new values.

### Implementation

Refactor `Settings` and `LoadSettings` to contain:

- preset and three scene overrides;
- adaptive profile;
- top-line global style and three overrides;
- animation policy and duration;
- capsule appearance;
- full-bar adaptive/static appearance;
- fallback color and capture grace period;
- fullscreen behavior and exclusions;
- foreground diagnostic override;
- debug logging.

Keep existing setting keys where their meaning is unchanged. Introduce new keys
only for new behavior. Do not expose sampling frequency, robust-reduction
thresholds, EMA, or hysteresis.

Update the Windhawk YAML settings block in English and Russian. Update local
installation defaults, but do not install or modify the registry in this slice.

### Verification

- Pure parser/default tests pass.
- `validate-public-mod.ps1` asserts the new settings sections and options.
- PowerShell syntax check passes.
- Production build passes.

### Proposed commit boundary

`feat: define Morph 1.0 presets and settings`

## 5. Slice 3 — prove exact property restoration before expanding ownership

This is a high-risk proof gate. Do not begin automatic foreground work until it
passes.

### Files

- Modify `mods/adaptive-taskbar-morph.wh.cpp`
- Add `tools/test-adaptive-property-restoration.ps1`
- Modify `tools/check-powershell-syntax.ps1`

### Implementation

Introduce a reusable captured-property abstraction that records, per element and
dependency property:

- whether a local value existed;
- the original local value or brush object;
- the restoration action (`SetValue` or `ClearValue`);
- whether Morph currently owns the property.

Use it first for existing background, border, opacity, margin, and corner-radius
properties. Restoration must be idempotent and must not replace a binding with a
literal value.

If WinRT cannot faithfully restore a specific binding/property combination,
mark that property unsupported and do not own it. The plan does not permit a
best-effort destructive fallback.

### Runtime proof

Create controlled styles with:

- a literal brush;
- no local value;
- a theme resource or binding where observable;
- custom margin and corner radius.

Load Morph, cycle all modes, reload settings, unload Morph, and compare the
post-unload property state to the captured baseline.

### Verification gate

- Exact restoration passes for every currently owned property.
- Partial initialization failure restores already-mutated properties.
- Repeated restoration is harmless.
- No foreground ownership is added until this gate is green.

### Proposed commit boundary

`refactor: make taskbar property ownership reversible`

## 6. Slice 4 — spatial palette core

### Files

- Modify `mods/adaptive-taskbar-morph.wh.cpp`
- Implement tests in `tests/adaptive-taskbar-morph-palette-tests.cpp`

### Tests first

Use deterministic pixel fixtures for:

- spatial red / green / blue left-center-right input;
- cool, warm, and mixed scenes;
- isolated white and saturated outliers;
- almost-black and almost-white inputs;
- legitimate solid colors;
- extreme neighboring hues requiring cohesion;
- Subtle, Balanced, and Vibrant ordering;
- perceptual change threshold and hysteresis;
- temporal smoothing and animation retarget source;
- no left/right collapse into one shared base.

### Implementation

Replace `BuildLiveAdaptiveTriplet` with pure structures and functions such as:

- `SpatialSampleSet`;
- `SpatialPalette`;
- `ReduceZoneRobustly`;
- `ApplyPaletteProfile`;
- `HarmonizeSpatialStops`;
- `ShouldAcceptPaletteChange`.

Use a linear or perceptually uniform working representation. Preserve ordered
left/center/right outputs. Keep all coefficients as named internal constants.

Do not add K-means, median cut, external libraries, or user-facing algorithm
sliders.

### Verification

- All fixture tests pass under `-Werror`.
- Existing Cool/Warm/Mixed differentiation is not regressed.
- Production build adds no new dependency.

### Proposed commit boundary

`feat: build robust spatial taskbar palettes`

## 7. Slice 5 — scene-aware capture sources

### Files

- Modify `mods/adaptive-taskbar-morph.wh.cpp`
- Add `tools/test-adaptive-capture-sources.ps1`
- Modify `tools/check-powershell-syntax.ps1`

### Tests first

Pure geometry tests cover:

- primary and secondary monitor rectangles;
- taskbar at different monitor coordinates;
- Desktop and Windowed composition regions;
- Maximized lower region;
- broader Maximized fallback region;
- taskbar exclusion and safety gap;
- narrow, high-DPI, and negative-coordinate monitors;
- auto-hide taskbar rectangles.

### Implementation

Replace the foreground-window-only `GetForegroundSampleTarget` contract with a
per-monitor request such as `AdaptiveSampleRequest` containing:

- monitor;
- resolved scene and visual mode;
- primary and fallback capture rectangles;
- reason and generation;
- whether foreground-window validation is relevant.

Refactor `CaptureBottomSamples` into a reusable `CaptureCompositionSamples`
path. Desktop must work without an eligible foreground window. Windowed samples
the actual composed monitor image. Maximized samples the lower region and uses
the broader region only after primary-region validity checks fail.

Keep GDI `BitBlt` for 1.0. Detect failure and suspicious protected/black output,
but treat a stable legitimate solid color as valid. HDR-native capture remains
out of scope.

### Verification

- Synthetic geometry tests pass.
- Desktop wallpaper changes produce different palettes.
- Windowed composition responds to visible windows and exposed wallpaper.
- Black bars trigger broader fallback without forcing every dark application to
  fallback.
- Two monitors produce independent sample requests and palettes.

### Proposed commit boundary

`feat: sample each Morph scene from visible monitor content`

## 8. Slice 6 — sampling lifecycle, grace period, and diagnostics

### Files

- Modify `mods/adaptive-taskbar-morph.wh.cpp`
- Extend `tests/adaptive-taskbar-morph-palette-tests.cpp`
- Modify `tools/test-adaptive-performance.ps1`
- Modify `tools/verify-adaptive-live.ps1`

### Tests first

Model worker decisions as pure state transitions and test:

- adaptive Full bar wakes the worker;
- Adaptive Color Only wakes the worker;
- Adaptive and Adaptive glow line wake the worker;
- Transparent with automatic foreground wakes the worker;
- Neutral line, Capsules with static foreground, and Windows default sleep;
- event requests debounce and generation-check correctly;
- periodic sampling uses 1000 ms;
- valid palette is held for 3000 ms after failure;
- persistent failure transitions once to fallback;
- recovery animates from the displayed state;
- per-monitor failures do not poison another monitor.

### Implementation

Replace the single foreground-target polling decision with a set of active
per-monitor adaptive consumers. Store validity time, last valid palette,
fallback state, request generation, and counters per monitor.

Expand diagnostics with scene, mode, source, palette age, capture status,
worker state, failure reason, checks, accepted changes, total microseconds, and
maximum microseconds.

### Verification

- Pure worker-state tests pass.
- `test-adaptive-performance.ps1` treats `TraceStayedIdle=False` as failure in a
  truly idle scene.
- The worker thread remains waiting outside adaptive consumers.
- Dynamic content updates at low frequency without continuous application.

### Proposed commit boundary

`feat: make adaptive sampling scene-aware and fail-safe`

## 9. Slice 7 — automatic unified foreground

Do this only after Slice 3 restoration proof passes.

### Files

- Modify `mods/adaptive-taskbar-morph.wh.cpp`
- Implement `tests/adaptive-taskbar-morph-contrast-tests.cpp`
- Add `tools/verify-adaptive-foreground.ps1`
- Modify `tools/check-powershell-syntax.ps1`

### Tests first

Test pure contrast selection for:

- three dark stops choosing light foreground;
- three light stops choosing dark foreground;
- mixed stops using the worst contrast;
- 4.5:1 text and 3:1 graphical thresholds;
- neither foreground passing, requiring background correction;
- hysteresis near the switch threshold;
- Windows default returning "do not own foreground";
- Transparent using composed-background samples;
- forced Light and Dark diagnostic overrides.

### Discovery proof

Inventory exact XAML foreground targets for:

- taskbar buttons and labels;
- Start/Search/Task View/Widgets icons;
- clock and date;
- system tray icons and chevron;
- primary and secondary taskbars.

For every target, record class/name, property, Windows build, and whether exact
restoration is supported. Unsupported elements remain native; they are not
silently overwritten.

### Implementation

Add `ContrastController` and a per-taskbar `ForegroundTargetRegistry`. Choose one
light/dark foreground per monitor from the worst rendered stop. Apply background
correction when required. Animate only targets with proven reversible ownership.

Windows default must restore and stop owning foreground. Other modes follow the
design-specific contrast source.

### Verification

- Pure contrast tests pass.
- Pixel samples prove text and graphic thresholds on light, dark, and mixed
  palettes.
- Primary and secondary taskbar elements switch together.
- Unload restores exact original foreground values.

### Proposed commit boundary

`feat: keep taskbar foreground readable on adaptive colors`

## 10. Slice 8 — top separator line

### Files

- Modify `mods/adaptive-taskbar-morph.wh.cpp`
- Extend `tests/adaptive-taskbar-morph-logic-tests.cpp`
- Extend `tools/verify-adaptive-pixels.ps1`

### Tests first

Test global and per-scene resolution for:

- Neutral default;
- Adaptive;
- Adaptive glow;
- None;
- Use global override;
- each scene override;
- adaptive-line consumer activation;
- Windows default suppressing every Morph-created line.

### Implementation

Create the 1 px line inside the taskbar XAML surface, clipped to taskbar bounds
and marked non-hit-testable. Do not create an HWND or change work area. Render:

- Neutral from the unified foreground at low opacity;
- Adaptive from the three current palette stops;
- Adaptive glow with a restrained inward effect;
- None as collapsed/zero opacity.

Windows default always collapses the Morph-created line and restores the
captured taskbar state, regardless of global or per-scene line configuration.

The line follows taskbar visibility and auto-hide without owning either.

### Verification

- Pixel captures distinguish all four options.
- Per-scene overrides resolve correctly.
- No pixels appear above application bounds.
- Auto-hide reveal and dismissal remain unchanged.

### Proposed commit boundary

`feat: add configurable taskbar separator line`

## 11. Slice 9 — coordinated system-aware transitions

### Files

- Modify `mods/adaptive-taskbar-morph.wh.cpp`
- Add `tests/adaptive-taskbar-morph-transition-tests.cpp`
- Modify `tools/test-adaptive-logic.ps1`
- Extend transition capture and verification tools

### Tests first

Test pure timeline and retarget math for:

- Follow Windows + animations enabled;
- Follow Windows + animations disabled;
- Always and Off;
- zero duration;
- 260 ms default;
- retarget from the current intermediate background, foreground, and line;
- fallback and recovery transitions;
- stale generation rejection.

### Implementation

Read the Windows animation preference through the appropriate system API and
resolve it with `AnimationPolicy`. Replace the hard-coded 420 ms palette timer
with the coordinated transition duration. Keep one logical transition state per
taskbar so background, foreground, opacity, and line settle together.

Do not animate taskbar geometry, placement, icon layout, or auto-hide.

### Verification

- Pure transition tests pass.
- Frame capture shows no jump when a target changes mid-animation.
- Windows animations Off produces immediate final pixels.
- Rapid switching ends at the latest requested scene and palette.

### Proposed commit boundary

`feat: coordinate Morph transitions with Windows animation settings`

## 12. Slice 10 — conflict detection and fail-safe mode

### Files

- Modify `mods/adaptive-taskbar-morph.wh.cpp`
- Add `tests/adaptive-taskbar-morph-conflict-tests.cpp`
- Add `tools/verify-adaptive-conflicts.ps1`
- Modify `tools/check-powershell-syntax.ps1`

### Tests first

Test normalized module-name detection for:

- Windows 11 Taskbar Styler;
- Dynamic Taskbar Transparency;
- TranslucentTB components;
- Taskbar Background Helper;
- ExplorerBlurMica;
- unrelated Explorer modules.

Test the fail-safe state machine:

- clean start;
- conflict present at initialization;
- conflict arrives after Morph is active;
- repeated property divergence;
- restoration succeeds;
- worker and animation stop;
- conflict disappears and requires an explicit lifecycle/settings
  reconciliation before resuming.

### Implementation

Add `ConflictDetector` using explicit loaded-module patterns and available XAML
consumer evidence. Detect property divergence without entering a write fight;
the first confirmed competing write triggers fail-safe.

Fail-safe sequence:

1. stop scheduling new writes;
2. stop animation and adaptive workers;
3. restore owned properties on the UI thread;
4. record conflict module/property/reason;
5. remain read-only until a settings or module lifecycle reconciliation confirms
   the conflict is gone.

Do not add a Force option in 1.0.

### Verification

- Each known mod is tested independently.
- Morph makes no visual writes while fail-safe is active.
- Load-order tests cover conflict-before-Morph and conflict-after-Morph.
- Explorer remains stable and baseline properties are restored.

### Proposed commit boundary

`feat: fail safely when another mod owns the taskbar`

## 13. Slice 11 — comprehensive verification tooling

### Files

- Modify `tools/verify-adaptive-live.ps1`
- Modify `tools/verify-adaptive-pixels.ps1`
- Modify `tools/test-adaptive-performance.ps1`
- Add `tools/test-adaptive-multimonitor.ps1`
- Add `tools/test-adaptive-auto-hide.ps1`
- Add `tools/verify-adaptive-restoration.ps1`
- Add `tools/verify-adaptive-release.ps1`
- Modify `tools/check-powershell-syntax.ps1`

### Requirements

Build a reusable evidence manifest containing:

- Windows build and display topology;
- DPI and taskbar rectangles;
- Windhawk and mod versions;
- exact production DLL and loaded DLL paths;
- both SHA-256 hashes;
- selected preset/settings;
- scene/mode/palette/foreground per monitor;
- worker and performance counters;
- screenshots and pixel probes;
- restoration comparison;
- conflicts tested;
- pass, fail, or not-tested status for every matrix row.

Scripts must restore any temporary settings, registry state, animation setting,
auto-hide state, windows, and Explorer state even after failure. Backups remain
local and ignored.

### Verification gates

1. Logic and syntax.
2. Optimized production build.
3. Single-monitor scene/mode matrix.
4. Spatial palette and foreground pixels.
5. Two physical monitors with mixed DPI.
6. Auto-hide and fullscreen.
7. Conflict and restoration matrix.
8. Idle, switching, and dynamic-content performance.
9. Loaded production DLL SHA-256 equality.

### Proposed commit boundary

`test: verify Morph 1.0 across runtime scenarios`

## 14. Slice 12 — documentation, assets, and release candidate

Do this only after all runtime gates pass.

### Files

- Modify `README.md`
- Modify `README.ru.md`
- Modify `CHANGELOG.md`
- Modify the embedded ModReadme and metadata in
  `mods/adaptive-taskbar-morph.wh.cpp`
- Modify `assets/README.md`
- Replace release images in `assets/` with verified captures
- Modify `tools/build-release-assets.ps1`
- Modify `tools/validate-public-mod.ps1`
- Modify `.github/workflows/validate.yml` if additional offline checks are
  portable to GitHub Actions

### Documentation rules

- Document five presets and the exact scene table.
- Explain spatial left/center/right adaptation without exposing internal knobs.
- Show Adaptive Color Only and all four top-line choices.
- State that foreground may switch light/dark.
- List hard conflicts and fail-safe behavior.
- Separate logic/build/runtime/pixel/performance evidence.
- Keep HDR-native capture in limitations.
- Use only real runtime captures without personal application content.
- Embed ModReadme images only from Windhawk-supported domains.
- Keep local installation in the developer section.
- Do not claim catalog availability before publication.

### Release validation

- Re-run the complete verification manifest from a clean Explorer restart.
- Build the optimized production DLL.
- Prove the loaded DLL hash matches the build.
- Re-run metadata and package validation.
- Inspect the final single-file official submission diff.
- Review README promises against the evidence manifest line by line.

### Proposed commit boundary

`docs: prepare verified Adaptive Taskbar Morph 1.0 release`

## 15. Final review before any commit or publication

Codex performs a final review of:

- full `git diff` from the approved baseline;
- all newly tracked files;
- absence of Palette companion files in standalone commits;
- no generated binaries, logs, registry files, personal shortcuts, or raw
  frames;
- no explicit AGY model override;
- logic, build, runtime, pixel, performance, restoration, conflict, and hash
  evidence;
- source metadata, license, attribution, English text, and Russian localization;
- official submission requirement that the catalog PR changes only
  `mods/adaptive-taskbar-morph.wh.cpp`.

Then present the exact proposed commit sequence and staged file list to the user.
Creating commits, pushing, creating a GitHub repository, or opening a PR still
requires separate explicit approval.
