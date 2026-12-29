# Security Policy

## Supported versions

| Version | Supported |
| --- | --- |
| `1.0.x` | Yes |
| Older local prototypes | No |

## Threat model

Adaptive Taskbar Morph is a Windhawk mod injected into `explorer.exe`. Because
it executes inside the Windows shell process:

- It validates target taskbar windows (`Shell_TrayWnd` /
  `Shell_SecondaryTrayWnd` owned by the current PID) before applying DWM or
  composition attributes.
- It performs **no network requests**, **no telemetry**, and **no custom
  runtime log file writes**.
- Diagnostic logging uses Windhawk's built-in `Wh_Log` only (disabled by
  default).
- On known conflicts with other taskbar XAML/background writers, it enters a
  read-only fail-safe mode and attempts to restore captured properties.

## Reporting a vulnerability

If you discover a security issue (such as a crash vector, privilege boundary
issue, or unsafe memory/handle handling inside `explorer.exe`):

1. **Do not** disclose sensitive details publicly before a fix is available.
2. Open a private security advisory via GitHub **Security → Advisories →
   Report a vulnerability** on this repository (or contact the maintainer via
   the GitHub profile listed in the mod metadata).
3. Include the Windows 11 build, Windhawk version, mod version/commit, and
   minimal reproduction steps without personal paths or unrelated logs.
