# Contributing to Adaptive Taskbar Morph

Thank you for your interest in contributing to Adaptive Taskbar Morph.

## Architecture constraint

Windhawk distributes mods as a single standalone `.wh.cpp` file. Keep all
production mod code in `mods/adaptive-taskbar-morph.wh.cpp`. Do not split the
mod into multiple runtime source/header files solely for stylistic separation.

Pure logic lives above the `// === Runtime implementation ===` marker so unit
tests in `tests/` can compile and execute without loading `explorer.exe` or
WinRT.

## Prerequisites

- Windows 11 x64 (`amd64`).
- [Windhawk](https://windhawk.net/) (provides Clang/MinGW-w64 toolchain and
  `windhawk.lib`).
- PowerShell 5.1 or PowerShell 7+.
- Node.js (optional, for `tools/test-showcase-motion.cjs` and
  `tools/test-short-demo.cjs`).

## Before opening a pull request

Run the local validation suite from the repository root:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test-adaptive-logic.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\check-powershell-syntax.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\validate-public-mod.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\check-docs-links.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\build-adaptive.ps1
```

If you change `tools/showcase-site/`, also run:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\test-showcase-site.ps1
node tools/test-showcase-motion.cjs
node tools/test-short-demo.cjs
```

## Guidelines

- Keep changes minimal and scoped to a single logical issue or feature.
- Do not add test-harness `#ifdef` guards into `mods/adaptive-taskbar-morph.wh.cpp`.
- Do not introduce custom runtime log files or `debugLogging` settings; use
  Windhawk's built-in `Wh_Log`.
- Do not commit generated binaries (`*.dll`, `*.exe`), logs, raw frames,
  registry exports, or personal paths.
- Use [Conventional Commits](https://www.conventionalcommits.org/) for commit
  messages.
- Report evidence honestly: distinguish logic-tested, build-tested,
  runtime-tested, and untested changes.
