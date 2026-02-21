@echo off
REM ============================================================
REM  BeakerBoss  –  build.bat
REM  Re-compiles the entire project using the bundled GCC.
REM  Run this whenever you edit any .c / .h file.
REM ============================================================

SET GCC=%~dp0..\w64devkit\w64devkit\bin\gcc.exe
SET SRC=%~dp0

echo.
echo  [BeakerBoss] Compiling...
echo.

"%GCC%" -std=c11 -Wall -Wextra -DUSE_ANSI -static -static-libgcc ^
    -o "%SRC%BeakerBoss.exe" ^
    "%SRC%main.c" ^
    "%SRC%inventory.c" ^
    "%SRC%reports.c" ^
    "%SRC%ui.c" ^
    "%SRC%utils.c"

IF %ERRORLEVEL% EQU 0 (
    echo.
    echo  [OK]  Build succeeded  -^>  BeakerBoss.exe
) ELSE (
    echo.
    echo  [!!]  Build FAILED.  See errors above.
    pause
)
