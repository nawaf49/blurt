# Blurt

Instant auto-typer for Windows. Put text in the box, focus another window, press **F8**, and the text appears there immediately.

## Download

Get `Blurt.exe` from the [latest release](https://github.com/nawaf49/blurt/releases/latest). Download it and double-click — nothing to install.

## Hotkeys

| Key | Action |
| --- | --- |
| `F8` | Blurt the text into the focused window |
| `F9` | Stop |

The hotkeys are global and work while another app is in front. You can also use the buttons in the window.

## Options

- **Loops** — repeat the text N times, or check `∞` for endless repeats.
- **Gap (ms)** — delay between passes. `0` means instant.
- **Auto-Enter** — press Enter after each pass.
- **Paste mode** — send `Ctrl+V` instead of typing. Useful for large text or apps that ignore synthetic keystrokes.

Settings and the last text are saved locally under `%APPDATA%\Blurt`.

## Notes

- Windows 10 or 11.
- If the target window runs as administrator, run Blurt as administrator too.
- Some games and secure password fields ignore simulated keystrokes.

## Build from source

Requires Visual Studio C++ build tools. Run `build.bat`; the executable is written to `build\Blurt.exe`.
