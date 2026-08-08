# Adaptive Taskbar Palette

Adaptive Taskbar Palette is a Windhawk companion for **Windows 11 Taskbar
Styler 1.8 or newer**. Taskbar Styler defines the panel geometry; Palette
provides per-monitor Desktop, Windowed and Maximized state, a live three-stop
gradient, contrast protection and smooth scene crossfades.

This is a local development build. It has not been published to GitHub or the
Windhawk catalog.

## Quick start

1. Install and enable Windows 11 Taskbar Styler 1.8 or newer.
2. Enable Adaptive Taskbar Palette. Do not enable Adaptive Taskbar Morph at the
   same time.
3. Select one of Taskbar Styler's built-in themes and copy the corresponding
   `controlStyles` entries from `styler-configs/`:
   - `translucent-taskbar-adaptive.yaml`;
   - `dock-like-adaptive.yaml`;
   - `frosty-glass-adaptive.yaml`.
4. Configure color profiles in Palette settings. Without an adapter, Palette's
   surfaces remain collapsed and Windows keeps its existing appearance.

## How it works

- Desktop means no eligible visible, unminimized window on that monitor.
- Windowed means eligible windows exist and none is maximized.
- Maximized has priority when at least one eligible maximized window exists.
- Peek and Win+Tab temporarily use Desktop. Win+D resolves to Desktop through
  the minimize events and the delayed final reconciliation.
- Five weighted patches above the taskbar become a left, center and right
  gradient. A per-monitor, per-scene cache prevents fallback flashes.
- WCAG relative luminance constrains every output stop to at least 4.5:1
  against the current Windows foreground color.

## Stable Styler interface

The mod injects `AdaptivePalette{Desktop|Windowed|Maximized}{Bar|Main|Tray}`
and `Grid#AdaptivePaletteState`. The state element exposes `Tag=0`, `1` or `2`.

Palette owns `Background`, `Opacity`, crossfade and hit testing on its surfaces.
Styler owns their visibility, dimensions, alignment, margin, corner radius and
border. See `styler-configs/author-template.yaml` for the complete contract.

## Performance and compatibility

Window classification is event-driven. A delayed enumeration only coalesces a
burst of window events; there is no idle enumeration loop. Screen sampling runs
about once per second only when an adaptive scene and a visible adapter surface
are active. Fixed and Disabled profiles leave the worker waiting for an event.

Dynamic Taskbar Transparency, TranslucentTB and other tools that continuously
rewrite the same taskbar background are unsupported. Taskbar Background Helper
can be used only as a native blur underlay. Themes that rewrite Palette-owned
`Background` or `Opacity` properties are unsupported.

## Current verification boundary

Pure logic and production compilation are automated. Live Explorer injection,
both mod load orders, multi-monitor behavior, rendered contrast and transition
motion still require the local runtime verification checklist before release.
