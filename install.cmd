@echo off
rem SPDX-License-Identifier: GPL-3.0-or-later
rem CCNerdScreenSaver - installs the screen saver to %SystemRoot%\System32 (run as administrator)
setlocal
cd /d "%~dp0"

net session >nul 2>&1
if errorlevel 1 (
    echo Please run this script as administrator.
    pause
    exit /b 1
)

set "SRC=x64\CCNerdScreenSaver.scr"
if /i "%PROCESSOR_ARCHITECTURE%"=="x86" if not defined PROCESSOR_ARCHITEW6432 set "SRC=x86\CCNerdScreenSaver.scr"
if not exist "%SRC%" (
    echo %SRC% not found.
    pause
    exit /b 1
)

set "DEST=%SystemRoot%\System32"
if defined PROCESSOR_ARCHITEW6432 set "DEST=%SystemRoot%\Sysnative"

copy /y "%SRC%" "%DEST%\CCNerdScreenSaver.scr" >nul
if errorlevel 1 (
    echo Copy failed.
    pause
    exit /b 1
)

echo CCNerdScreenSaver installed. Opening the screen saver settings...
start "" control.exe desk.cpl,,@screensaver
exit /b 0
