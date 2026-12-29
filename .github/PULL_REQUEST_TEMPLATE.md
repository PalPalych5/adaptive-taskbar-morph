## Summary

Describe what changed and why.

## Evidence & Verification

- [ ] `tools\test-adaptive-logic.ps1` (all 8 C++23 suites under `-Werror`)
- [ ] `tools\build-adaptive.ps1` (strict `-Werror -fsyntax-only` and `-O2` link)
- [ ] `tools\check-powershell-syntax.ps1`
- [ ] `tools\validate-public-mod.ps1`
- [ ] `tools\check-docs-links.ps1`
- [ ] Runtime verification performed (if applicable — specify Windows 11 build, display setup, and preset/mode tested)

## Checklist

- [ ] Single standalone `mods/adaptive-taskbar-morph.wh.cpp` preserved
- [ ] No test-harness `#ifdef` guards or custom runtime log files introduced
- [ ] No generated binaries, logs, raw frames, or personal paths committed
- [ ] Documentation updated if behavior, settings, or limitations changed
- [ ] Verification claims distinguish logic-tested, build-tested, runtime-tested, and untested areas
