@echo off
setlocal
cd /d "%~dp0"

where cl >nul 2>nul
if not errorlevel 1 goto build

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto notools

for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR goto notools
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul

:build
if not exist build mkdir build
rc /nologo /fo build\resource.res src\resource.rc
if errorlevel 1 exit /b 1

cl /nologo /O2 /MT /W3 /utf-8 /DUNICODE /D_UNICODE ^
  src\blurt.c build\resource.res /Fo:build\ ^
  /link /SUBSYSTEM:WINDOWS /OUT:build\Blurt.exe ^
  user32.lib gdi32.lib comctl32.lib dwmapi.lib uxtheme.lib winhttp.lib comdlg32.lib ^
  shell32.lib ole32.lib uuid.lib advapi32.lib msimg32.lib d2d1.lib dwrite.lib
if errorlevel 1 exit /b 1

echo built build\Blurt.exe
exit /b 0

:notools
echo Visual Studio C++ build tools not found.
exit /b 1
