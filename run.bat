@echo off
cd /d "%~dp0"
where pythonw >nul 2>nul
if %errorlevel%==0 (
  start "" pythonw app.py
  exit /b
)
where python >nul 2>nul
if %errorlevel%==0 (
  start "" python app.py
  exit /b
)
echo Python 3 is required. Install it from https://python.org and try again.
pause
