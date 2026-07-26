# Morphing FrostyGlass Taskbar — Design

Date: 2026-07-26  
Status: Approved; rendering correction approved after first runtime screenshots

## Summary

Morphing FrostyGlass Taskbar is a standalone Windhawk mod for the modern
Windows 11 taskbar. With auto-hide disabled as a documented prerequisite, the
taskbar remains visible and presents two visual states without moving or fading
taskbar content:

- Desktop state: the centered task area and system tray look like separate
  FrostyGlass-style islands surrounded by transparent space.
- Maximized state: a full-width glass strip fades in while the two local island
  backgrounds, borders, and optional geometry fade or morph away.

The first version prioritizes stability, stationary icons, correct per-monitor
window state, and a convincing crossfade. It does not attempt to physically
merge separate XAML objects.

## Goals

- Implement one self-contained mod at
  `mods/morphing-frostyglass-taskbar.wh.cpp`, injected only into `explorer.exe`.
- Track maximized state independently for every monitor.
- Keep taskbar icons, labels, clocks, and system buttons at stable positions
  throughout state transitions.
- Animate only owned background, border, and optional geometry properties.
- Use event-driven monitoring instead of permanent high-frequency polling.
- Recover after taskbar XAML recreation, display/DPI changes, and Explorer
  restart.
- Restore all captured properties and native composition state on unload.
- Provide settings, installation instructions, attribution, known limitations,
  and a manual test matrix in `README.md`.

## Non-goals

- Physical geometric union of the task and tray XAML objects.
- Moving, resizing, or fading icons and text during a transition.
- Changing the Windows taskbar auto-hide preference.
- Supporting the classic Windows 10 taskbar implementation.
- Runtime coexistence with Windows 11 Taskbar Styler or another XAML
  Diagnostics consumer in the first version.
- Claiming runtime correctness from compilation alone.

## Standalone Compatibility Policy

The implementation obtains a live taskbar element through a `Taskbar.View.dll`
symbol hook and traverses its existing `XamlRoot` on the taskbar UI thread. It
does not open a second XAML Diagnostics session. The reliable first version
still owns the relevant FrostyGlass properties and requires users to disable
Windows 11 Taskbar Styler while this mod is enabled so two mods don't overwrite
the same brushes, margins, and borders.

The README will also instruct users to disable TranslucentTB,
ExplorerBlurMica, and other tools that attach to the taskbar through XAML
Diagnostics. Taskbar auto-hide and mods that hide the taskbar must be disabled
if the user wants the taskbar to remain continuously visible.

## Source References and Attribution

The implementation will study and adapt narrowly scoped code from:

- `ramensoftware/windhawk-mods/mods/taskbar-background-helper.wh.cpp`:
  per-monitor maximized-window tracking, taskbar-to-monitor mapping, excluded
  program lookup, WinEvent hooks, Peek, Win+Tab, and native taskbar background
  composition.
- `ramensoftware/windhawk-mods/mods/taskbar-content-presenter-injector.wh.cpp`:
  `Taskbar.View.dll` symbol hooks, conversion of a live native taskbar object
  to `FrameworkElement`, UI-thread dispatch, and `XamlRoot` traversal.
- `ramensoftware/windhawk-mods/mods/dynamic-taskbar-transparency.wh.cpp`:
  the WindhawkBlur-style `XamlCompositionBrushBase`, Direct2D effect
  definitions, and per-element compositor brush construction.
- `ramensoftware/windhawk-mods/mods/windows-11-taskbar-styler.wh.cpp`:
  taskbar XAML target research and XAML value construction.
- `ramensoftware/windows-11-taskbar-styling-guide/Themes/FrostyGlass/README.md`:
  visual values and the small subset of taskbar-specific styling targets.

Adapted GPL code will retain the upstream GPLv3 notice, source links, and
implementation attribution. Unrelated FrostyGlass rules for menus, Alt+Tab,
search flyouts, and other shell surfaces will not be copied.

## Selected Rendering Approach

The primary backend is XAML-first:

1. Locate the stock full-width taskbar rectangle:
   `Taskbar.TaskbarBackground#BackgroundControl > Grid >
   Rectangle#BackgroundFill`.
2. Create an owned WindhawkBlur-style composition brush for each target
   element, using the compositor that owns that element.
3. Make only the full-width rectangle visible and assign its owned blur brush.
4. Assign separate owned blur brushes to the two local islands.
5. Animate the background rectangle and local brush opacities independently of
   taskbar content.

The composition brush is based on the current official
`dynamic-taskbar-transparency.wh.cpp` implementation. It derives from
`XamlCompositionBrushBase` and composes:

- a compositor backdrop source;
- a Gaussian blur effect;
- a translucent color flood over the blurred backdrop.

The ordinary XAML `AcrylicBrush` backend is removed. The first real-taskbar
screenshots showed that it switched to its fully opaque `FallbackColor`, which
produced a nearly black full-width slab and an opaque tray rectangle. The
official implementation also documents `AcrylicBrush` as unreliable on
multi-monitor taskbars.

If composition-brush construction fails, the affected target receives a
`SolidColorBrush` whose alpha exactly matches the configured tint opacity. The
fallback therefore loses blur but can never become an opaque black slab.

If the stock rectangle is missing,
the backend falls back to applying the Taskbar Background Helper composition
technique to the taskbar HWND for that monitor. The XAML and native full-width
backends are alternatives; they are not rendered simultaneously.

This approach preserves the preferred stock XAML path while retaining a
reliable per-monitor fallback.

## XAML Ownership

The mod changes only the following targets:

### Center task island

`Taskbar.TaskbarFrame > Grid#RootGrid`

Owned or captured properties:

- `Background`
- `BorderBrush`
- `BorderThickness`
- `CornerRadius`
- `Margin`
- `BackgroundSizing`, when available

The grid's `Opacity` is never changed because that would also fade icons and
text.

### System tray island

`Grid#SystemTrayFrameGrid`

Owned or captured properties:

- `Background`
- `BorderBrush`
- `BorderThickness`
- `CornerRadius`
- `Margin`
- `BackgroundSizing`, when available

The grid's `Opacity` is never changed.

### Full-width strip

`Taskbar.TaskbarBackground#BackgroundControl > Grid >
Rectangle#BackgroundFill`

Owned or captured properties:

- `Visibility`
- `Fill`
- `Opacity`

The rectangle contains no taskbar content, so its opacity can be animated
safely.

Icon containers, task buttons, clock elements, tray buttons, and their layout
properties are not modified.

## Visual States

### Desktop

- Full-width strip opacity: `0`.
- RootGrid background and border brush opacity: `1`.
- SystemTrayFrameGrid background and border brush opacity: `1`.
- Island blur amount: `18`.
- Island tint: neutral `#323232` at `15%` alpha.
- RootGrid margin: `0,4,0,4`.
- SystemTrayFrameGrid margin: `12,4,12,4`.
- Island corner radius: `10`.
- Island border thickness: `1`.
- Island border: a subtle vertical gray gradient rather than a bright solid
  outline.

These margins are applied once and remain fixed during normal crossfades. The
initial activation can restyle the taskbar, but maximizing and restoring a
window does not move the icon containers.

### Maximized

- Full-width strip opacity: `1`.
- RootGrid background and border brush opacity: `0`.
- SystemTrayFrameGrid background and border brush opacity: `0`.
- Full-width blur amount: `24`.
- Full-width tint: neutral `#323232` at `22%` alpha.
- Full-width strip has no large outer corner radius.
- Icon, clock, and tray content remain unchanged.

With `advancedGeometryMorph` disabled, the invisible islands keep their desktop
geometry. This avoids layout passes during normal transitions.

### Experimental geometry

When `advancedGeometryMorph` is enabled:

- Corner radius can animate from `10` to `0`.
- Top and bottom margin can animate from desktop Insets to maximized Insets.
- Border thickness can animate from `1` to `0`.

`animateCornerRadius` and `animateMargins` independently control those
subfeatures. Geometry animation is explicitly experimental because it can
trigger layout jitter on some Windows builds.

## Internal Components

The single source file is divided into four logical components.

### WindowStateTracker

- Enumerates existing windows during initialization.
- Tracks the set of qualifying maximized windows for every `HMONITOR`.
- Updates state on create, destroy, show, hide, cloak, uncloak, and location
  changes.
- Filters shell, child, invisible, cloaked, minimized, no-activate, Peek, and
  excluded windows.
- Resolves Win32 process paths and packaged application IDs for exclusions.
- Separates true maximized state from exact-monitor fullscreen state so
  `fullscreenBehavior` can be applied.
- Treats Peek and Win+Tab as temporary desktop presentation modes.

No permanent polling timer is used.

### TaskbarVisualRegistry

- Hooks task-button visual-state updates in `Taskbar.View.dll` and uses the
  resulting live `FrameworkElement` as a safe entry point.
- Traverses the element's existing `XamlRoot` on its owning UI thread.
- Detects the primary and secondary taskbar XAML hosts.
- Maps each taskbar HWND and visual tree to an `HMONITOR`.
- Holds `winrt::weak_ref` references to the three target elements.
- Captures original dependency-property values before the first modification.
- Removes stale entries and rebinds when taskbar visuals are destroyed and
  recreated.

### MorphAnimator

- Runs all XAML operations on the matching taskbar UI thread.
- Animates owned brush opacities and the background rectangle's opacity.
- Uses `CubicEase` with `EasingMode=EaseOut`.
- Stops a superseded animation only after reading its current effective values.
- Writes those effective values as the new base values, then starts the
  replacement transition from there.
- Applies the final state instantly when animation is disabled or duration is
  zero.

### FullWidthBackdrop

- Chooses the XAML rectangle backend when its visual and composition brush are
  usable.
- Creates every composition brush against its target element's compositor.
- Falls back to a translucent solid brush, with the same configured alpha, if
  composition effect construction fails.
- Falls back per taskbar to native HWND composition when XAML initialization
  fails.
- Restores the original XAML fill or native accent policy during teardown.
- Keeps fallback animation finite and scoped to an active transition.

## Event and Thread Flow

1. Initialization enumerates current taskbars and qualifying application
   windows.
2. Each taskbar visual registration captures its original properties.
3. The tracker produces a state change only when the qualifying-window set for
   a monitor crosses between empty and non-empty.
4. The change is dispatched to the UI thread of the taskbar on that monitor.
5. The registry resolves weak references again before each operation.
6. The animator transitions from the current visual values to the target
   values.
7. Display or XAML recreation events discard invalid visual state and repeat
   visual registration without restarting Explorer.

WinEvent callbacks never access XAML objects directly.

## Animation and Cancellation

Default animation duration is 260 ms. XAML animations use the compositor-backed
Storyboard path and do not require a frame timer.

The V1 native fallback switches its taskbar HWND composition at the transition
boundary while the local XAML brushes still animate. `animationFps` is retained
for a later alpha-interpolated native fallback; it has no effect while the stock
XAML background is available.

Full-width and local backgrounds crossfade concurrently:

- Maximizing: full-width `0 → 1`, local brushes `1 → 0`.
- Restoring: full-width `1 → 0`, local brushes `0 → 1`.

Rapid maximize/restore sequences continue from the currently displayed values
instead of restarting at an endpoint.

## Settings

The Windhawk settings block exposes:

| Setting | Default | Behavior |
| --- | ---: | --- |
| `enabledAnimation` | `true` | Animate or apply states immediately |
| `animationDurationMs` | `260` | Transition duration |
| `animationFps` | `60` | Native fallback frame rate |
| `desktopTopInset` | `4` | Desktop island top inset |
| `desktopBottomInset` | `4` | Desktop island bottom inset |
| `desktopCornerRadius` | `10` | Desktop island radius |
| `maximizedTopInset` | `0` | Experimental maximized top inset |
| `maximizedBottomInset` | `0` | Experimental maximized bottom inset |
| `maximizedCornerRadius` | `0` | Experimental maximized radius |
| `desktopTintColor` | `#323232` | Desktop island tint |
| `desktopTintOpacity` | `0.15` | Desktop island tint opacity |
| `maximizedTintColor` | `#323232` | Full-width strip tint |
| `maximizedTintOpacity` | `0.22` | Full-width strip tint opacity |
| `blurAmount` | `18` | Desktop island Gaussian blur strength |
| `maximizedBlurAmount` | `24` | Full-width Gaussian blur strength |
| `animateCornerRadius` | `true` | Experimental radius animation toggle |
| `animateMargins` | `false` | Experimental margin animation toggle |
| `advancedGeometryMorph` | `false` | Enables experimental geometry changes |
| `fullscreenBehavior` | `ignore` | `ignore` or `treatAsMaximized` |
| `excludedPrograms` | `[""]` | Process, path, or application-ID exclusions |
| `debugLogging` | `false` | Detailed event and visual-tree logging |

Numeric values are clamped to safe ranges. Malformed colors fall back to their
documented defaults. Normal operation logs only initialization failures and
unrecoverable backend errors; event-level logs require `debugLogging=true`.

## Special Shell Modes

- Peek start temporarily forces desktop visuals on all taskbars; Peek end
  restores the tracked state.
- Win+Tab temporarily forces desktop visuals and triggers a rescan when it
  closes.
- Show Desktop naturally removes hidden or cloaked windows from the qualifying
  sets.
- Virtual desktop switches are handled through cloak/uncloak events followed by
  state reconciliation.

## Error Handling and Teardown

- Every XAML access first resolves a weak reference and verifies the element.
- Missing elements disable styling only for the affected taskbar.
- A failed composition brush first degrades to a translucent solid brush.
- A missing full-width XAML backdrop switches only that taskbar to the native
  fallback.
- Exceptions are caught at WinRT/UI-thread boundaries and do not escape into
  Explorer.
- Unload first prevents new work, removes WinEvent hooks, stops the monitoring
  thread, cancels timers and Storyboards, and waits for active callbacks.
- Original XAML dependency-property values are restored on each surviving
  taskbar UI thread.
- Native taskbar composition is restored only for HWNDs changed by this mod.
- Cached HWNDs, monitors, weak references, and captured values are then cleared.

## Verification Strategy

Compilation is necessary but not sufficient.

### Automated and local checks

- Compile with the Windhawk compiler and fix all compiler and linker errors.
- Verify settings parsing and safe-range normalization.
- Review every XAML access for UI-thread dispatch and weak-reference resolution.
- Review hook/thread/timer lifetime and unload ordering.
- Review every modified dependency property for a corresponding restoration
  path.
- Confirm that debug-only event logs are guarded.
- Confirm that no fallback brush can become more opaque than its configured
  tint opacity.

### Manual taskbar matrix

The README will contain a result table for:

- One monitor and two monitors.
- 100%, 125%, 150%, and 200% scaling where hardware permits.
- Maximize/restore by caption button, Win+Up, and title-bar double click.
- Fast switching between two maximized windows.
- Closing and minimizing the final maximized window.
- Win32 and UWP/WinUI applications.
- Excluded processes and packaged application IDs.
- Virtual desktop switching, Win+Tab, Peek, and Show Desktop.
- Moving a maximized window between monitors.
- Monitor disconnect/reconnect and resolution/DPI changes.
- Explorer restart and mod unload/reload.
- Sleep/resume.
- Animation disabled and experimental geometry enabled.
- Bright and dark wallpaper regions to verify that the brush is genuinely
  translucent rather than using an opaque fallback.

For every scenario, the reviewer records state detection, icon stability,
animation continuity, visual artifacts, crashes, and restoration behavior.
Screenshots or a recording are required before describing the visual result as
verified.

## Known Limitations

- Windows 11 Taskbar Styler must be disabled because it owns the same taskbar
  dependency properties. Disabling other taskbar XAML/composition tools is
  recommended during initial validation.
- The mod does not alter Windows auto-hide; a continuously visible taskbar
  requires auto-hide to be disabled separately.
- Future Windows builds can rename or restructure private taskbar XAML. Missing
  targets are handled safely but cannot be styled.
- Composition blur and the native fallback can vary between Windows builds and
  graphics configurations.
- The solid-color safety fallback preserves transparency but has no blur.
- The V1 native fallback changes alpha at the transition boundary instead of
  interpolating it frame-by-frame.
- `advancedGeometryMorph` can introduce layout jitter and is not part of the
  stable default path.
- Real taskbar testing is required for multi-monitor mapping, blur quality,
  animation smoothness, sleep/resume, and Explorer recreation.

## Deliverables

- `mods/morphing-frostyglass-taskbar.wh.cpp`
- `README.md`
- Attribution and list of adapted portions
- Installation and conflict-disable instructions
- FrostyGlass tint and opacity tuning guide
- Known limitations
- Manual test matrix with verified, failed, and not-run states
