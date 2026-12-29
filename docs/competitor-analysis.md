# Competitor Analysis & Windhawk Overlap Assessment

This document compares **Adaptive Taskbar Morph** against active Windows 11
taskbar customization mods and external tools, and evaluates the project
against the official Windhawk overlap policy.

## 1. Comparison matrix

| Project | Type | Primary mechanism | Per-monitor scenes | 3-zone spatial adaptive gradient | Built-in Capsules / Full bar / Adaptive Color Only | Automatic unified foreground contrast | Key limitations / overlap with Morph |
| --- | --- | --- | --- | --- | --- | --- | --- |
| **Adaptive Taskbar Morph** (this project) | Windhawk mod | Event-driven WinEvent tracker + XAML surface ownership + optional GDI composition sampling | Desktop, Windowed, Maximized | Yes (Left / Center / Right) | Yes (5 modes, 5 presets) | Yes (4.5:1 text target in logic; rendered foreground separately tracked) | Windows 11 x64 only; conflicts with other taskbar background/XAML writers |
| **Windows 11 Taskbar Styler** | Windhawk mod | XAML visual tree style/theme injection | No built-in Desktop/Windowed/Maximized scene machine | No | No (requires theme/XAML rules) | No | High overlap on `RootGrid` / `SystemTrayFrameGrid` / `BackgroundFill`; static rules rather than live content-adaptive scenes |
| **Floating Taskbar** (and dock-style mods such as MacOS Style Dock / DynamicDock) | Windhawk mod | Geometry/margin/layout transformation into a floating dock | No | No | No | No | Focuses on layout/margins; Morph preserves native taskbar bounds and icon sizing |
| **Top Taskbar Bleed** | Windhawk mod | Samples maximized window top edge/title bar for a top-docked taskbar bleed panel | Maximized focus for top-docked bar | Title-bar/edge bleed, experimental gradient | No capsule/transparent/scene-preset system | Not a unified per-monitor light/dark foreground controller | Built specifically for top-docked taskbars (`Taskbar on top for Windows 11`) |
| **Dynamic Taskbar Transparency** | Windhawk mod | Adjusts XAML background opacity by state (desktop, Start, maximized) | Partial state switching | No | Opacity/transparency only | No | Overlap on taskbar background ownership; no frosted capsules, no 3-zone spatial gradient, no contrast protection |
| **Adaptive Tray Contrast** | Windhawk mod | Character-level / icon-level foreground contrast switching behind transparent taskbars | No background scene ownership | No (reads behind text/icons only) | No background modes | Yes (per-character / per-icon focus) | Complementary concept conceptually, but overlaps on foreground property ownership; does not manage taskbar backgrounds or scenes |
| **TranslucentTB** | External Win32 app | DWM / `SetWindowCompositionAttribute` (Clear, Acrylic, Opaque; legacy Blur on Win10 / Win11 22000) | Dynamic Desktop / Maximized / Start / Search states | No | No capsules or spatial gradient | No | External process; no XAML capsule surfaces; legacy `Blur` mode is limited on modern Windows 11 builds |
| **Taskbar Background Helper** | Windhawk mod | Companion helper for *Windows 11 Taskbar Styler* | Maximized / always | No | No standalone modes | No | Designed to pair with Taskbar Styler rather than run standalone |
| **Taskbar brightness and opacity tuner** | Windhawk mod | Separate opacity/dimming control for taskbar background vs icons/text (OLED focus) | No | No | No | No | Targets brightness/opacity tuning rather than content-adaptive scenes |

## 2. Official Windhawk overlap policy

Per the official `ramensoftware/windhawk-mods` guidance (**Overlap with
existing mods**), the catalog prefers **one mod per purpose**:

- **Insufficient reasons on their own** to ship a separate mod:
  - *"It is simpler or has fewer options."*
  - *"It fixes a bug or adds a small feature to an existing mod."*
  - *"It is a fork with extra features or a bundle of existing mods."*
- **Valid reasons** for a separate mod:
  - A **fundamentally different concept** or distinct problem/use case.
  - A **different implementation with different technical trade-offs** that
    users of an existing mod may not want to carry.

## 3. Why Adaptive Taskbar Morph is a separate mod

Adaptive Taskbar Morph does not simply restyle the taskbar with static XAML or
bundle existing transparency presets:

1. **Different concept**: It models each monitor's taskbar independently across
   **Desktop**, **Windowed**, and **Maximized** scenes, morphing both surface
   geometry (Capsules ↔ Full bar ↔ Transparent ↔ Adaptive Color Only ↔ Windows
   default) and color palette as visible content changes.
2. **Spatial color sampling + contrast safety**: In adaptive modes it samples
   three ordered horizontal zones (Left, Center, Right) from the composed
   image above the taskbar, applies robust outlier-resistant reduction, and
   computes a unified light/dark foreground decision with hysteresis and
   fallback grace handling.
3. **Different technical trade-offs**: It combines WinEvent window tracking,
   XAML property capture/restore with fail-safe conflict handling, and an
   on-demand low-frequency GDI composition sampler that sleeps when no adaptive
   consumer is active. Static stylers (*Taskbar Styler*), opacity-only mods
   (*Dynamic Taskbar Transparency*), and dock layout mods (*Floating Taskbar*)
   do not carry that sampling, foreground ownership, or fail-safe machinery.
4. **Cannot be reduced to a small PR** to *Windows 11 Taskbar Styler*,
   *Dynamic Taskbar Transparency*, or *Top Taskbar Bleed* without substantially
   changing their scope, dependency surface, and ownership model.

## 4. Compatibility posture

Because Windows 11 taskbar customization mods frequently mutate the same
private XAML elements (`RootGrid`, `SystemTrayFrameGrid`, `BackgroundFill`) and
foreground brushes, **Adaptive Taskbar Morph 1.0 treats competing taskbar
background/XAML writers as hard conflicts** and enters a read-only fail-safe
mode when one is detected. Verified multi-mod coexistence is **not** claimed in
1.0.
