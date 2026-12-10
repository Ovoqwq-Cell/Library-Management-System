@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion
cd /d "%~dp0"

set GPP=E:\Dev-Cpp\TDM-GCC-64\bin\g++.exe
if not exist "%GPP%" set GPP=E:\qt\Tools\mingw530_32\bin\g++.exe

if not exist build mkdir build

set SRC=
for %%f in (src\*.cpp) do set SRC=!SRC! "%%f"

echo ===== building =====
"%GPP%" -std=c++17 -Wall -Iinclude !SRC! -o build\library_min.exe
if errorlevel 1 (
    echo.
    echo [BUILD FAILED] send the error above to AI
    pause
    exit /b 1
)
echo build ok, starting...
echo.

build\library_min.exe
pause
