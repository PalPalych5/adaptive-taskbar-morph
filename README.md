# Adaptive Taskbar Morph

[Русская версия](README.ru.md)

![Windows 11](https://img.shields.io/badge/Windows-11-0078D4?logo=windows11)
![Windhawk](https://img.shields.io/badge/Windhawk-mod-5B5BD6)
![Version](https://img.shields.io/badge/version-1.0.0-2EA043)
![License](https://img.shields.io/badge/license-GPL--3.0-blue)

**Three scenes. Five styles. One adaptive taskbar.**

![Real Desktop, Windowed, Cool, Warm, and Mixed sequence](assets/hero.gif)

Adaptive Taskbar Morph changes the Windows 11 taskbar background according to
what is happening on each monitor. It can keep floating glass capsules on the
desktop, use another appearance around normal windows, and morph into an
adaptive full-width bar for maximized windows.

![Desktop, windowed, and maximized scenes](assets/hero-static.png)

### The gradient follows visible content

The three lower hero panels are unmodified runtime captures. The colored area
is the visible maximized-window content; the dark strip directly below it is
the real adaptive Full bar. All captures use the public default adaptive
strength of 65%.

The sampler reported clearly different center colors for the same taskbar:
Cool `#0F2B37`, Warm `#491C1E`, and Mixed `#2F222F`.

![Cool adaptive Full bar](assets/screenshots/adaptive-cool.png)

![Warm adaptive Full bar](assets/screenshots/adaptive-warm.png)

![Mixed adaptive Full bar](assets/screenshots/adaptive-mixed.png)

## What it does

The mod tracks eligible top-level windows without continuous window polling and
resolves one scene independently for every monitor:

| Scene | Condition |
| --- | --- |
| **Desktop** | No eligible visible, non-minimized windows |
| **Windowed** | At least one normal window and no maximized window |
| **Maximized** | At least one maximized window |

Every scene can use one of five background modes:

| Mode | Result |
| --- | --- |
| **Capsules** | Frosted glass capsules around taskbar buttons and the system tray |
| **Full bar** | A full-width bar with 3-zone spatial adaptive gradient or static color |
| **Adaptive Color Only** | Standard Windows 11 taskbar geometry with dynamic adaptive tint |
| **Windows default** | The original Windows taskbar background and geometry |
| **Transparent** | No taskbar background; icons and controls remain active |

### Real mode gallery

**Capsules**

![Capsules mode in Explorer](assets/screenshots/capsules.png)

**Full bar**

![Full bar mode in Explorer](assets/screenshots/full-bar.png)

**Adaptive Color Only**

![Adaptive Color Only mode in Explorer](assets/screenshots/adaptive-color-only.png)

**Windows default**

![Restored Windows taskbar background](assets/screenshots/windows-default.png)

**Transparent**

![Transparent taskbar background with controls intact](assets/screenshots/transparent.png)

The legacy four-preset overview is retained in `assets/presets.png`; all five
individual visual modes now have verified runtime captures in
`assets/screenshots/`.

## Presets

| Preset | Desktop | Windowed | Maximized | Description |
| --- | --- | --- | --- | --- |
| **Adaptive Morph** | Capsules | Capsules | Full bar | Balanced adaptation for everyday multitasking (default) |
| **Adaptive Color Only** | Adaptive Color Only | Adaptive Color Only | Adaptive Color Only | Standard Windows taskbar geometry with dynamic adaptive tint |
| **Minimal** | Transparent | Transparent | Full bar | Clear background until a maximized window needs an adaptive bar |
| **Always Capsules** | Capsules | Capsules | Capsules | Compact frosted islands in all three scenes |
| **Always Full bar** | Full bar | Full bar | Full bar | Continuous immersive color bar across all window states |

### Adaptive Morph

Balanced adaptation for everyday use: Capsules / Capsules / Full bar.

![Adaptive Morph: Desktop, Windowed, and Maximized](assets/presets/adaptive-morph.png)

### Adaptive Color Only

Maintains the standard Windows 11 taskbar appearance while tinting the native bar to harmonize with the active window content in all scenes.

### Minimal

A clear desktop with adaptive emphasis: Transparent / Transparent / Full bar.

![Minimal: Desktop, Windowed, and Maximized](assets/presets/minimal.png)

### Always Capsules

Compact separated surfaces in all three scenes.

![Always Capsules: Desktop, Windowed, and Maximized](assets/presets/always-capsules.png)

### Always Full bar

A continuous adaptive bar in all three scenes.

![Always Full bar: Desktop, Windowed, and Maximized](assets/presets/always-full-bar.png)

Each scene can override the selected preset. Capsule and full-bar appearance is
configured once, keeping the Windhawk settings page compact and consistent.

### Spatial Adaptation & Visual Accents

- **3-Zone Spatial Palette**: In Full bar mode, the taskbar dynamically samples spatial colors across the screen width: Left (Start, Search, Widgets), Center (App icons), and Right (System tray, Clock). This creates a subtle horizontal flow harmonizing with active application content rather than a flat single-tone slab.
- **Readability & Contrast Protection**: Taskbar icon and text colors choose a
  unified light or dark foreground using a 4.5:1 text-contrast target. Pure
  logic covers the threshold; direct measurement of the rendered foreground
  remains a separate runtime verification item.
- **Top Separator Line**: Configurable boundary between the taskbar and application windows:
  - **Neutral hairline**: Subtle 1px neutral border separating the taskbar from content.
  - **Adaptive hairline**: Tinted 1px border matching the adaptive accent color.
  - **Adaptive glow**: Soft glowing edge reflecting window colors.
  - **None**: Seamless borderless blend into the application area.
- **Windows Animation Coordination**: Seamlessly respects the user's Windows animation settings (`Follow Windows`, `Always`, `Off`).

## Highlights

- Per-monitor Desktop, Windowed, and Maximized scenes.
- Event-driven window tracking with burst coalescing and a settle check.
- Smooth, retargetable transitions between custom and native backgrounds.
- Adaptive full-bar color sampled from the visible area above the taskbar.
- Adaptive capture sleeps unless a visible background, separator line, or
  automatic foreground currently consumes adaptive input.
- Process name, path, and application ID exclusions.
- English and Russian Windhawk metadata and settings.
- Best-effort restoration of captured XAML properties when the mod unloads,
  with logic tests and selected live smoke coverage.

## Installation

### Windhawk catalog

The catalog submission is prepared but not published yet.

### Local installation

1. Install [Windhawk](https://windhawk.net/).
2. Choose **Create a new mod**.
3. Replace the editor contents with
   [`mods/adaptive-taskbar-morph.wh.cpp`](mods/adaptive-taskbar-morph.wh.cpp).
4. Compile the mod and exit editing mode.
5. Enable it and open **Settings**.

Do not enable the old `Morphing FrostyGlass Taskbar` local prototype at the same
time.

## Compatibility & Fail-Safe Architecture

The mod targets private Windows 11 taskbar XAML inside `explorer.exe`. Avoid
combining it with mods or tools that also replace:

- `RootGrid` or `SystemTrayFrameGrid` backgrounds;
- `TaskbarBackground > BackgroundFill`;
- taskbar geometry, height, placement, or auto-hide behavior;
- the same XAML Diagnostics connection.

Known conflicting tools include **Windows 11 Taskbar Styler**, **Taskbar
Background Helper**, taskbar auto-hide mods, TranslucentTB, ExplorerBlurMica,
and geometry-changing taskbar docks.

### Fail-Safe Collision Protection

Morph detects known competing modules and observed writes to properties it
owns. On detection it enters a read-only fail-safe and attempts to restore the
values captured before Morph changed them. Conflict classification and recovery
state are logic-tested; exhaustive live testing with every third-party tool is
not claimed.

See [docs/competitor-analysis.md](docs/competitor-analysis.md) for a detailed
comparison with other Windows 11 taskbar mods and tools and how this project
relates to the official Windhawk overlap policy.

## Performance model

Window create, destroy, show, hide, move, minimize, restore, foreground, Peek,
and task-view events update a per-monitor registry. Rapid bursts are coalesced
before the final scene is reconciled.

There is no continuous window enumeration. The adaptive color worker waits when
no visible background, separator line, or automatic foreground needs adaptive
input. When active, it performs a low-frequency verification sample so
GPU-rendered and changing application content can still update the tint.

Diagnostic logging uses Windhawk's built-in `Wh_Log` (disabled by default
with zero overhead). No separate runtime log file is created.

## Limitations

- Windows 11 x64 (`amd64`) only; ARM64 is not currently supported. Untested
  Windows 11 builds, ARM64, and arbitrary multi-monitor/mixed-DPI setups are
  not claimed as fully verified.
- **Private Windows ABI & symbol risk**: depends on private `Taskbar.View.dll`
  symbols (`UpdateVisualStates`), the x64 C++/WinRT vtable offset used to
  obtain `FrameworkElement` from native implementations, undocumented Win32 APIs
  (`SetWindowCompositionAttribute`, `GetWindowBand`), and private taskbar XAML
  element names (`RootGrid`, `SystemTrayFrameGrid`, `BackgroundFill`, etc.).
  Windows updates can break these assumptions.
- Does not hide the taskbar or change icon sizes.
- **HDR displays**: capture currently uses the GDI desktop-composition path.
  HDR-native capture and tone-mapping validation are not included in 1.0.
- A borderless fullscreen window is ignored by default; it can use the
  Maximized profile through settings.
- A crash-free run is not proof of complete compatibility across all builds or
  third-party tools, and short performance smoke tests are not proof of the
  absence of long-term memory or handle leaks.
- Real multi-monitor, DPI, fullscreen, and third-party compatibility results
  must be reported separately from compilation status.

## Verification & Development

The verification harness records the evidence each gate actually collects.
Safe logic/build checks run normally; tests that change auto-hide or minimize
windows require explicit `-IncludeStateChangingLiveTests`. If any gate is
skipped, the manifest reports `PARTIAL`, not release-ready.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\verify-adaptive-release.ps1
```

1. **Logic & Syntax**: 8 pure C++ logic test suites under `-Werror` and strict PowerShell syntax checks.
2. **Optimized Production Build**: Clean compilation without warnings or debug symbols.
3. **Scene contracts**: Pure Desktop, Windowed, and Maximized resolver coverage.
4. **Palette fixtures**: Background pixels, spatial differentiation, and
   candidate foreground contrast; this does not sample rendered foreground.
5. **Display topology**: Current topology inventory plus pure geometry coverage.
6. **Auto-hide/fullscreen smoke test**: State-changing and opt-in.
7. **Conflict/restoration contracts**: Logic and source-shaped recovery checks.
8. **Performance smoke test**: State-changing and opt-in; results are recorded,
   not generalized beyond the tested session.
9. **Binary verification**: SHA-256 equality between built and loaded DLL.

To run individual pure logic unit tests:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test-adaptive-logic.ps1
```

To build the standalone production DLL:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\build-adaptive.ps1
```

To verify reproducible builds, metadata, and documentation links:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test-reproducible-build.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\check-powershell-syntax.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\validate-public-mod.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\check-docs-links.ps1
```

The official Windhawk submission is the single standalone file
`mods/adaptive-taskbar-morph.wh.cpp`. See [CONTRIBUTING.md](CONTRIBUTING.md)
and [SECURITY.md](SECURITY.md) for contributor and security guidance.


## Credits

This project adapts GPL-3.0 code and techniques from:

- [Taskbar Background Helper](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-background-helper.wh.cpp)
  by Michael Maltsev;
- [Taskbar Content Presenter Injector](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-content-presenter-injector.wh.cpp)
  by Lockframe;
- [Dynamic Taskbar Transparency](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/dynamic-taskbar-transparency.wh.cpp)
  by 11581.

## License

[GNU General Public License v3.0](LICENSE).
