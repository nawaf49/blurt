<div align="center">

# Blurt

**A lightweight, portable Windows auto-typer with multi-pool text management, coordinate click automation, and global hotkeys.**

[![Latest Release](https://img.shields.io/github/v/release/nawaf49/blurt?style=for-the-badge&label=Latest%20Release)](https://github.com/nawaf49/blurt/releases/latest)
[![Platform](https://img.shields.io/badge/Platform-Windows%2010%20%7C%2011-0078D4?style=for-the-badge&logo=windows&logoColor=white)](https://github.com/nawaf49/blurt)
[![Downloads](https://img.shields.io/github/downloads/nawaf49/blurt/total?style=for-the-badge&label=Downloads)](https://github.com/nawaf49/blurt/releases)

[Features](#features) • [Quick Start](#quick-start) • [Hotkeys](#hotkeys) • [Build](#build-from-source)

<img src="assets/screenshot.png" alt="Blurt app screenshot" width="760" />

</div>

## Features

- **Unlimited Message Pools:** Keep separate text pools for different tasks, auto-numbered (`1`, `2`, `3`, ...) with renaming disabled.
- **Flexible Delivery:** Send lines in Sequential, Random, or Shuffle order using simulated keystrokes or clipboard paste, with Enter or Shift+Enter line endings.
- **Timing & Auto-Stop:** Control loops and delays (Seconds to Years), add Random delay variation, and stop automatically after a time limit or message count.
- **Click Steps:** Run an ordered list of coordinate clicks before or during a run, with per-step delay and enable/disable controls.
- **Focus Lock & Tray:** Pause when focus leaves the target window, and keep Blurt running in the system tray with global hotkeys active.
- **Built-in Updates:** Checks for updates on startup and in the background, with manual "Check now" available in the About card.

## Quick Start

1. Download `Blurt.exe` from the [Releases](https://github.com/nawaf49/blurt/releases/latest) page.
2. Add your text lines to the Message Pool.
3. Focus the target window and press **F8** to start typing.

> [!NOTE]
> If the target app is running as Administrator, run Blurt as Administrator too.

## Hotkeys

| Key | Action |
| --- | --- |
| `F8` | Start typing |
| `F9` | Stop |
| `F10` | Pause |
| `F11` | Resume |

Click a hotkey button in Blurt to rebind it. Press **Esc** to cancel while choosing a new key.

## Build from Source

Requires the Visual Studio C++ Build Tools (Windows 10 or 11).

```bat
build.bat
```

This builds the portable executable at `build\Blurt.exe`.
