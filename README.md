# Blurt

Instant auto-typer for Windows. Paste text, press **F8**, and it appears in whatever window has focus.

- No typing delay: text lands in milliseconds.
- Dark interface, single window, no background clutter.
- Zero dependencies: Python 3.9+ with the standard library only.

## Run

Double-click `run.bat`, or:

```
python app.py
```

## Hotkeys

| Key | Action |
| --- | --- |
| `F8` | Blurt the text into the focused window |
| `F9` | Stop |

The hotkeys are global, so they work while another app is in front. If the **Blurt** button is used instead, Blurt returns focus to the last window before typing.

## Options

- **Loops** - repeat the text N times, or check `∞` for endless repeats.
- **Gap (ms)** - per-character delay. `0` means instant.
- **Auto-Enter** - press Enter after each pass.
- **Paste mode** - send `Ctrl+V` instead of typing. Useful for very large text or apps that ignore synthetic keystrokes.

Settings and the last text are saved to `%APPDATA%\Blurt\settings.json`.

## Notes

- Windows 10 or 11.
- Windows blocks synthetic input to elevated windows. If the target runs as administrator, run Blurt as administrator too.
- Some games (raw input) and secure password fields ignore simulated keystrokes.
