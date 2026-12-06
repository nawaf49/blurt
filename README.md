# Blurt

Blurt types the text in its Message Pool into whatever window you had focused. Put your text in, focus the other window, press F8. Press F9 to stop.

Download `Blurt.exe` from Releases and run it. No installer. Blurt puts its own `Blurt` shortcut on your desktop and in the Start Menu the first time it runs, and refreshes it if the exe moves.

There are no start or stop buttons. F8 starts, F9 stops, F10 pauses and F11 resumes. Click the hotkey buttons in Blurt to change any of them; Esc cancels while choosing a key. Pause only works during a run, Resume only works while paused, and Stop ends the run completely. Blurt won't type into itself — focus another window first.

The badge beside the Blurt title shows the current state: Idle, Running, Paused or Listening. It tints green while running, amber while paused, and blue while listening. While a run is running or paused it also shows loop and line progress, such as `Running · Loop 4/∞ · Line 2/2`. The activity banner along the bottom reports app events such as run progress, settings changes and pool switches. Its accent stripe tints by event type: gray for settings, green for success, amber for warnings, red for errors and blue while busy.

The Message Pool button above the text shows the active pool and a live character, word and line count. Hover it for the full count of the active pool. Open it to switch pools, create a new one with `+ New Pool`, or rename, duplicate and delete existing pools; delete asks first. Pools are unlimited and keep separate text.

Lines are numbered on the left so you can see what goes first, and the line being typed is highlighted while a run is running or paused. Paste, Copy and Clear do what they say; Clear asks first. Export and Import save or load a `.txt` file.

Loops is how many times the text repeats. Tick Infinite for no limit; the loop field shows `∞` and is disabled. Delay sets the wait after each line before the next one is sent, including between passes, with Seconds, Minutes, Hours, Days, Months or Years as the unit. Tick Jitter to randomize each wait between 0 and the Delay. `0` means no delay: lines go at full speed, and a short safety gap is added between repeated passes so an endless run cannot flood the input queue.

Order chooses Sequential, Random (lines picked at random, repeats allowed) or Shuffle (every line once per pass in a fresh order). Typing chooses simulated keystrokes or an instant clipboard Paste, and each line finishes with either Enter or Shift+Enter. Every pass ends on a new line. F9 always stops immediately, even during a `0` delay run.

Settings and your pools stay in `%APPDATA%\Blurt`. The window is DPI aware and scales cleanly at 1080p, 1440p, 4K and any Windows display scaling. Hover any control to see what it does. Click the pin in the top-right header to keep Blurt above other windows; the choice is remembered across restarts. Click the power icon beside it to start Blurt with Windows; that choice is remembered too.

Blurt checks for a newer release as soon as it starts, and keeps checking quietly in the background. Click the version label in the top-right corner to check again right away. It only installs an update when no run is in progress.

Windows 10 or 11. If the target app is running as admin, run Blurt as admin too. Some games and secure password fields ignore simulated keystrokes.

To build, install the Visual Studio C++ build tools and run `build.bat`. The exe ends up in `build\Blurt.exe`.
