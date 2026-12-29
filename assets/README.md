# Visual assets

Release assets in this directory must come from real runtime captures of
Adaptive Taskbar Morph. The generated planning mockup is intentionally not used
as release evidence.

- `hero.gif` — real Desktop → Windowed → Cool → Warm → Mixed sequence.
- `hero-static.png` — scenes plus three adaptive gradient palettes.
- `presets.png` — legacy four-preset overview; Adaptive Color Only still needs
  a verified elevated runtime capture via `tools\capture-adaptive-modes.ps1`
  (no synthetic mockups are committed).
- `presets/*.png` — full-width, three-scene detail cards for each preset (`adaptive-morph.png`, `minimal.png`, `always-capsules.png`, `always-full-bar.png`).
- `screenshots/adaptive-*.png` — raw Cool, Warm, and Mixed runtime captures.
- `screenshots/*.png` — individual runtime captures for scenes (`desktop.png`, `windowed.png`, `maximized.png`) and visual modes (`capsules.png`, `full-bar.png`, `windows-default.png`, `transparent.png`).
