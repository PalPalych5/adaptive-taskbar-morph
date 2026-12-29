# Changelog

## 1.0.0

- **Per-Monitor Scene Model**: Independent Desktop, Windowed, and Maximized scenes resolved per monitor without continuous window polling.
- **Five Visual Modes**: Capsules, Full bar, Adaptive Color Only, Windows default, and Transparent.
- **Five Presets**: Adaptive Morph, Adaptive Color Only, Minimal, Always Capsules, and Always Full bar with per-scene manual overrides.
- **3-Zone Spatial Palette**: Adaptive Full bar samples Left (Start/Search), Center (Apps), and Right (Tray/Clock) stops for balanced, seamless color blending.
- **Readability & Contrast Protection**: Dynamic light/dark foreground selection with a logic-tested 4.5:1 text-contrast target.
- **Top Separator Line**: Four boundary styles (Neutral hairline, Adaptive hairline, Adaptive glow, and None).
- **Windows Animation Coordination**: Seamless transition speed synchronization with system animation settings.
- **Fail-Safe Ownership Contracts**: Collision detection and best-effort restoration of captured properties on unload.
- **Performance Architecture**: Low-frequency adaptive worker sleeping whenever adaptive Full bar is inactive, with rapid burst coalescing.
- **Full Localization**: Complete English and Russian metadata, settings, descriptions, and documentation.
- **Evidence-Aware Verification**: Verification manifest distinguishes passed, skipped, logic-tested, pixel-fixture, and live checks.
- **Engineering Hardening**: Removed test-harness `#ifdef` guards from production source, replaced custom file logging with Windhawk's built-in `Wh_Log`, hardened fail-safe off-UI-thread restoration, adaptive worker handle/generation lifecycle, `VisualWriteLease` lock scope, boxed WinRT property restoration checks, and Win32/WinRT exception boundaries.
- **CI & Documentation**: GitHub Actions runs PowerShell syntax checks, metadata validation, docs link/version checks, showcase tests, all 8 C++23 logic test suites (`-Werror`), and a Windhawk production DLL build. Added `CONTRIBUTING.md`, `SECURITY.md`, PR template, and `docs/competitor-analysis.md`.
