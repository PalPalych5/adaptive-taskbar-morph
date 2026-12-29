# Agent instructions

Before changing Adaptive Taskbar Morph, read these documents:

1. `docs/design/2026-08-08-adaptive-taskbar-morph-1.0-design.md`
2. `docs/plans/2026-08-08-adaptive-taskbar-morph-1.0-implementation-plan.md`

Work on one approved slice at a time. Do not commit, push, publish, reset,
clean, or overwrite unrelated changes without explicit user authorization.
Independently run the relevant tests and production build before claiming
verification:

- `tools\test-adaptive-logic.ps1` (8 C++23 unit test suites under `-Werror`)
- `tools\build-adaptive.ps1` (strict `-Werror -fsyntax-only` and `-O2` link)
- `tools\check-powershell-syntax.ps1`
- `tools\validate-public-mod.ps1`
- `tools\check-docs-links.ps1`

Keep the standalone Morph branch (`main`) isolated from the Palette
companion experiment (`experiment/adaptive-taskbar-palette`). Do not commit
generated binaries, logs, registry exports, raw frames, or personal
application content.
