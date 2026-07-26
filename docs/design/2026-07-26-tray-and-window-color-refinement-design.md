# Tray and Window-Color Refinement Design

## Scope

Refine the verified `0.4.1` taskbar visuals without moving taskbar content:

- balance the empty space at both horizontal ends of the desktop system-tray
  pill;
- make the maximized strip visibly follow the foreground maximized window's
  sampled colors instead of being dominated by the wallpaper backdrop.

The centered desktop pill, normal icon sizes, full-width square geometry, blur,
state tracking, and unload restoration remain unchanged.

## System tray pill

`SystemTrayFrameGrid` content and hit targets must not be resized or shifted.
The grid's current background and border move to a decorative
`Windows.UI.Xaml.Controls.Border` inserted behind its children.

The decorative border:

- is not hit-testable;
- extends 8 DIP beyond the visible tray content on both the left and right;
- keeps the existing vertical inset, corner radius, glass brush, border brush,
  and state-transition opacity;
- is removed during unload while the original grid properties are restored.

The border bounds are refreshed when the tray layout changes. Updates smaller
than 0.5 DIP are ignored to prevent layout churn.

## Adaptive maximized strip

The existing lower-edge sampler remains the source of the left, center, and
right gradient stops. It already samples the foreground maximized window
correctly; the visual mismatch comes from composition weights.

The approved composition is:

- adaptive sampled gradient opacity: 65%;
- neutral maximized veil: 10%;
- blurred taskbar backdrop remains underneath.

This reduces wallpaper dominance while preserving visible glass. A dark gray
Codex window should therefore produce a predominantly gray strip, while a
colored application should produce a related three-stop horizontal gradient.

The initial and prolonged-failure fallback uses `maximizedTintColor`, not the
desktop pill tint.

## Stability and privacy

- Sampling remains bounded to small regions immediately above the taskbar.
- No screenshot, pixel buffer, window title, or sampled history is persisted.
- Color updates remain smoothed and generation-checked on the XAML dispatcher.
- Tray decoration never participates in taskbar item measurement or input.
- All added XAML objects and modified properties have an unload restoration
  path.

## Verification

After installation, verify:

1. Desktop: the chevron hover background has approximately 8 DIP of glass to
   its left, and the clock has the same visual reserve on the right.
2. Desktop: taskbar and tray items do not move when the mod reloads.
3. Maximized Codex: the strip is predominantly neutral gray rather than
   wallpaper purple.
4. Maximized colored application: left, center, and right regions follow the
   lower edge of that window.
5. Maximized geometry remains edge-to-edge, square, and free of dark end caps.
6. Show Desktop, restore, window switching, Explorer restart, and mod unload do
   not leave stale backgrounds or padding.
