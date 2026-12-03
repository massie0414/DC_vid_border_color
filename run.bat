@echo off
rem Launch border.elf in Flycast (C:\flycast\flycast.exe)
cd /d "%~dp0"
if not exist border.elf (
    echo border.elf not found. Run build.bat first.
    exit /b 1
)
start "" /D "C:\flycast" "C:\flycast\flycast.exe" "%~dp0border.elf"
