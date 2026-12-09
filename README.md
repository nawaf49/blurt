# Blurt

Blurt types the text in its Message Pool into whatever window you had focused. Put your text in, focus the other window, press F8. Press F9 to stop.

Download `Blurt.exe` from Releases and run it. No installer. Blurt puts its own `Blurt` shortcut on your desktop and in the Start Menu the first time it runs, and refreshes it if the exe moves.

There are no start or stop buttons. F8 starts, F9 stops, F10 pauses and F11 resumes. Click the hotkey buttons in Blurt to change any of them; Esc cancels while choosing a key. If a key is already taken by another app, or already used by another Blurt action, the activity banner warns you and the old key is kept. Pause only works during a run, Resume only works while paused, and Stop ends the run completely. Blurt won't type into itself — focus another window first.

The badge beside the Blurt title shows the current state: Idle, Running, Paused or Listening. It tints green while running, amber while paused, and blue while listening. While a run is running or paused it also shows loop and line progress, such as `Running · Loop 4/∞ · Line 2/2`. Hover the badge for a session summary: how many messages Blurt has sent and how long it has actively typed since launch. Paused time, Dry Run previews and stopped lines are not counted, and the totals reset when Blurt restarts. The activity banner along the bottom reports app events such as run progress, settings changes and pool switches. Its accent stripe tints by event type: gray for settings, green for success, amber for warnings, red for errors and blue while busy.

The Message Pool button above the text shows the active pool and a live character, word and line count. Hover it for the full count of the active pool. Open it to switch pools, create a new one with `+ New Pool`, or rename, duplicate and delete existing pools; delete asks first. Pools are unlimited and keep separate text. Press Ctrl+F to search inside a large pool: Enter jumps to the next match, Shift+Enter to the previous one, and Esc closes the search bar.

Lines are numbered on the left so you can see what goes first, and the line being typed is highlighted while a run is running or paused. Paste, Copy and Clear do what they say; Clear asks first. Export and Import save or load a `.txt` file. Ctrl+Z undoes an edit and Ctrl+Y redoes it. Blurt also writes a timestamped snapshot to `%APPDATA%\Blurt\snapshots` before Clear, Paste and Import overwrite the pool, so nothing is lost by accident.

Loops is how many times the text repeats. Tick Infinite for no limit; the loop field shows `∞` and is disabled. Delay sets the wait after each line before the next one is sent, including between passes, with Seconds, Minutes, Hours, Days, Months or Years as the unit. Tick Jitter to randomize each wait between 0 and the Delay. `0` means no delay: lines go at full speed, and a short safety gap is added between repeated passes so an endless run cannot flood the input queue. Under the options gear you can also stop a run automatically after a set number of minutes or total messages.

Order chooses Sequential, Random (lines picked at random, repeats allowed) or Shuffle (every line once per pass in a fresh order). Typing chooses simulated keystrokes or an instant clipboard Paste, and each line finishes with either Enter or Shift+Enter. Every pass ends on a new line. F9 always stops immediately, even during a `0` delay run.

Tick Dry Run to preview a run in the activity banner (for example, `[Dry Run] Would send: "tsd"`) without sending any keystrokes or pasting anything. Tick Focus Lock to bind a run to the window you started it from: if focus moves elsewhere, the run pauses instead of typing into the wrong place.

Click steps adds an optional ordered list of coordinate clicks that runs once at the start of a run, before any typing. Open it from the `Click steps` control in the Run panel. Set X and Y, or press `Capture pointer` and then F8 while hovering the target to record its screen position. Add a step for each click, adjust its delay (milliseconds or seconds), reorder with Up and Down, or untick a step to skip it without deleting it. Tick the enable box at the top to turn the list on, then press Done. Clicks are off by default, each step can wait as long as you like before the next one, and the activity banner reports `Click 1/3 at X, Y` as they run. Dry Run never clicks. When Focus Lock is on, the window that receives the last click becomes the run's target.

The options gear in the header opens tray, cue, auto-stop and per-pool settings. Turn on “Minimize and close to the system tray” to keep Blurt running with its global hotkeys active while hidden; right-click the tray icon to Start, Pause, Resume, Stop, Switch Pool or Quit. Blurt can also play a subtle chime, flash the taskbar button or show a Windows notification when a run finishes, pauses or trips a safeguard. Turn on “Remember settings for each Message Pool” to give every pool its own Loops, Delay, Order, Typing Mode and Jitter settings, loaded automatically when you switch.

Settings, pools and pool profiles stay in `%APPDATA%\Blurt`. The window is DPI aware and scales cleanly at 1080p, 1440p, 4K and any Windows display scaling. Hover any control to see what it does. Click the power icon beside the version label to start Blurt with Windows; that choice is remembered too.

Blurt checks for a newer release as soon as it starts, and keeps checking quietly in the background. Click the version label in the top-right corner to open a compact About and Shortcuts card: it lists the global hotkeys, a short What’s New note, the live update state and a `Check now` button. The card closes with Esc or by clicking elsewhere. It only installs an update when no run is in progress.

Windows 10 or 11. If the target app is running as admin, run Blurt as admin too. Some games and secure password fields ignore simulated keystrokes.

To build, install the Visual Studio C++ build tools and run `build.bat`. The exe ends up in `build\Blurt.exe`.
