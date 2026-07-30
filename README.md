# Adaptive Taskbar Morph

[Русская версия](README.ru.md)

![Windows 11](https://img.shields.io/badge/Windows-11-0078D4?logo=windows11)
![Windhawk](https://img.shields.io/badge/Windhawk-mod-5B5BD6)
![Version](https://img.shields.io/badge/version-1.0.0-2EA043)
![License](https://img.shields.io/badge/license-GPL--3.0-blue)

**Three scenes. Four styles. One adaptive taskbar.**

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

Every scene can use one of four background modes:

| Mode | Result |
| --- | --- |
| **Capsules** | Frosted capsules around taskbar buttons and the system tray |
| **Full bar** | A full-width bar with adaptive or static color |
| **Windows default** | The original Windows taskbar background and geometry |
| **Transparent** | No taskbar background; icons and controls remain active |

### Real mode gallery

**Capsules**

![Capsules mode in Explorer](assets/screenshots/capsules.png)

**Full bar**

![Full bar mode in Explorer](assets/screenshots/full-bar.png)

**Windows default**

![Restored Windows taskbar background](assets/screenshots/windows-default.png)

**Transparent**

![Transparent taskbar background with controls intact](assets/screenshots/transparent.png)

![Preset comparison](assets/presets.png)

## Presets

### Adaptive Morph

Balanced adaptation for everyday use: Capsules / Capsules / Full bar.

![Adaptive Morph: Desktop, Windowed, and Maximized](assets/presets/adaptive-morph.png)

### Minimal

A clear desktop with adaptive emphasis: Transparent / Capsules / Full bar.

![Minimal: Desktop, Windowed, and Maximized](assets/presets/minimal.png)

### Always Capsules

Compact separated surfaces in all three scenes.

![Always Capsules: Desktop, Windowed, and Maximized](assets/presets/always-capsules.png)

### Always Full bar

A continuous adaptive bar in all three scenes.

![Always Full bar: Desktop, Windowed, and Maximized](assets/presets/always-full-bar.png)

Each scene can override the selected preset. Capsule and full-bar appearance is
configured once, keeping the Windhawk settings page compact and consistent.

## Highlights

- Per-monitor Desktop, Windowed, and Maximized scenes.
- Event-driven window tracking with burst coalescing and a settle check.
- Smooth, retargetable transitions between custom and native backgrounds.
- Adaptive full-bar color sampled from the visible area above the taskbar.
- Adaptive capture sleeps unless an adaptive Full bar is currently needed.
- Process name, path, and application ID exclusions.
- English and Russian Windhawk metadata and settings.
- Full restoration of captured XAML properties when the mod unloads.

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

## Compatibility

The mod targets private Windows 11 taskbar XAML and `explorer.exe`. Avoid
combining it with mods or tools that also replace:

- `RootGrid` or `SystemTrayFrameGrid` backgrounds;
- `TaskbarBackground > BackgroundFill`;
- taskbar geometry, height, placement, or auto-hide behavior;
- the same XAML Diagnostics connection.

Known likely conflicts include **Windows 11 Taskbar Styler**, **Taskbar
Background Helper**, taskbar auto-hide mods, TranslucentTB, ExplorerBlurMica,
and geometry-changing taskbar mods. Other Windhawk mods generally matter only
when they hook the same Explorer/taskbar path; test them one at a time.

## Performance model

Window create, destroy, show, hide, move, minimize, restore, foreground, Peek,
and task-view events update a per-monitor registry. Rapid bursts are coalesced
before the final scene is reconciled.

There is no continuous window enumeration. The adaptive color worker waits when
the resolved mode is not an adaptive Full bar. When active, it performs a
low-frequency verification sample so GPU-rendered and changing application
content can still update the tint.

Debug logging and the runtime trace are disabled by default.

## Limitations

- Windows 11 x86-64 only.
- Depends on private `Taskbar.View.dll` symbols and XAML structure that can
  change with Windows updates.
- Does not hide the taskbar or change icon sizes.
- A borderless fullscreen window is ignored by default; it can use the
  Maximized profile through settings.
- Real multi-monitor, DPI, fullscreen, and third-party compatibility results
  must be reported separately from compilation status.

## Development

Run the pure scene/preset contract tests:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test-adaptive-logic.ps1
```

Run the strict syntax check and optimized production link:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\build-adaptive.ps1
```

The official Windhawk submission is the single standalone file
`mods/adaptive-taskbar-morph.wh.cpp`.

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
