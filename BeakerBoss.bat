@echo off
REM ============================================================
REM  BeakerBoss  –  BeakerBoss.bat
REM  One-click launcher  –  double-click this to start the app.
REM ============================================================

CD /D "%~dp0"

REM  Enable ANSI colour support (Windows 10 v1511+)
REG ADD HKCU\Console /v VirtualTerminalLevel /t REG_DWORD /d 1 /f >nul 2>&1

REM  Launch the application
BeakerBoss.exe

REM  Only pause if the exe exits with a non-zero code (crash / error)
IF %ERRORLEVEL% NEQ 0 (
    echo.
    echo  [!!] BeakerBoss exited with error code %ERRORLEVEL%.
    echo       Please check the source and rebuild with build.bat
    pause
)
