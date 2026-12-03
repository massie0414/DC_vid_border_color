@echo off
rem Run make in the DreamSDK (C:\DreamSDK) environment
cd /d "%~dp0"
"C:\DreamSDK\opt\dreamsdk\dreamsdk-runner.exe" make %*
