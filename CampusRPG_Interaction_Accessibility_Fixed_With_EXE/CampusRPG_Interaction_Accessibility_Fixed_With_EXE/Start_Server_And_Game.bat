@echo off
cd /d "%~dp0"
start "Campus RPG Server" "%~dp0CampusRPGServer.exe"
timeout /t 1 /nobreak >nul
start "" "%~dp0CampusRPG.exe"
