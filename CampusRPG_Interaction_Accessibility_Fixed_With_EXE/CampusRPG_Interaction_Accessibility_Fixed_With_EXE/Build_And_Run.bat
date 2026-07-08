@echo off
powershell -ExecutionPolicy Bypass -File "%~dp0scripts\build_standalone_windows.ps1"
if errorlevel 1 pause & exit /b 1
start "Campus RPG Server" "%~dp0CampusRPGServer.exe"
timeout /t 1 /nobreak >nul
start "Campus RPG" "%~dp0CampusRPG.exe"
