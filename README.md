# Blurt

Blurt types the text in its box into whatever window you had focused. Put your text in, focus the other window, press F8. Press F9 to stop.

Download `Blurt.exe` from Releases and run it. No installer.

There are no start or stop buttons. F8 starts and F9 stops. Click the hotkey buttons in Blurt to change either one; Esc cancels while choosing a key. Blurt won't type into itself — focus another window first.

Lines are numbered on the left so you can see what goes first. Paste, Copy and Clear do what they say; Clear asks first. Export and Import save or load a `.txt` file.

Loops is how many times the text repeats. Tick Infinite for no limit; the loop field shows `∞` and is disabled. Seconds per message sets the delay between passes, with seconds, minutes, hours, days, months or years as the unit. `0` means no delay. Every pass ends on a new line.

Settings and your last text stay in `%APPDATA%\Blurt`.

Every 60 seconds Blurt checks GitHub for a newer release. It only installs an update when no run is in progress.

Windows 10 or 11. If the target app is running as admin, run Blurt as admin too. Some games and secure password fields ignore simulated keystrokes.

To build, install the Visual Studio C++ build tools and run `build.bat`. The exe ends up in `build\Blurt.exe`.
