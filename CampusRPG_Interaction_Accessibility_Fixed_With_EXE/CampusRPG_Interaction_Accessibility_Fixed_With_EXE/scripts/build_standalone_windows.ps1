$ErrorActionPreference = "Stop"
Set-Location (Split-Path -Parent $PSScriptRoot)

Write-Host "=== Build CampusRPG native Win32 edition ===" -ForegroundColor Cyan

if (-not (Get-Command g++ -ErrorAction SilentlyContinue)) {
    throw "g++ was not found. Install MinGW-w64 and reopen PowerShell."
}

& g++ `
    -std=c++17 `
    -O2 `
    -s `
    -mwindows `
    -nostdlib `
    "-Wl,-e,WinMainCRTStartup" `
    -o CampusRPG.exe `
    standalone_win32\CampusRPG_Standalone.cpp `
    -lkernel32 `
    -luser32 `
    -lgdi32 `
    -lmsimg32 `
    -lwinmm `
    -lws2_32

if ($LASTEXITCODE -ne 0 -or -not (Test-Path "CampusRPG.exe")) {
    throw "Game build failed. CampusRPG.exe was not created."
}

& g++ `
    -std=c++17 `
    -O2 `
    -s `
    -mwindows `
    -nostdlib `
    "-Wl,-e,WinMainCRTStartup" `
    -o CampusRPGServer.exe `
    standalone_win32\CampusRPGServer_Standalone.cpp `
    -lkernel32 `
    -luser32 `
    -lgdi32 `
    -lws2_32

if ($LASTEXITCODE -ne 0 -or -not (Test-Path "CampusRPGServer.exe")) {
    throw "Server build failed. CampusRPGServer.exe was not created."
}

Write-Host "Build successful." -ForegroundColor Green
Write-Host "Game:   CampusRPG.exe"
Write-Host "Server: CampusRPGServer.exe"
