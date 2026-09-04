# Agent instructions

Before changing Adaptive Taskbar Morph, read these documents:

1. `docs/design/2026-08-08-adaptive-taskbar-morph-1.0-design.md`
2. `docs/plans/2026-08-08-adaptive-taskbar-morph-1.0-implementation-plan.md`

Work on one approved slice at a time. Do not commit, push, publish, reset,
clean, or overwrite unrelated changes without explicit user authorization.
Independently run the relevant tests and production build before claiming
verification.

Keep the standalone Morph branch (`main`) isolated from the Palette
companion experiment (`experiment/adaptive-taskbar-palette`). Do not commit
generated binaries, logs, registry exports, raw frames, or personal
application content.
