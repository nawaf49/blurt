# Blurt

Blurt types the text in its box into whatever window you had focused. Put your text in, focus the other window, press F8. Press F9 to stop.

Download `Blurt.exe` from Releases and run it. No installer.

The box holds your text. Paste, Copy and Clear do what they say. Export and Import save or load a `.txt` file. Loops is how many times it repeats, and `0` means keep going. Gap is the delay between passes, `0` means none. Each pass ends on a new line.

Settings and your last text stay in `%APPDATA%\Blurt`.

Every 60 seconds Blurt checks GitHub for a newer release. It only installs an update when no run is in progress.

Windows 10 or 11. If the target app is running as admin, run Blurt as admin too. Some games and secure password fields ignore simulated keystrokes.

To build, install the Visual Studio C++ build tools and run `build.bat`. The exe ends up in `build\Blurt.exe`.
