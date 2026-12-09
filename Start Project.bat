@echo off
cd /d "%~dp0"
rem Start the local web server in a minimized window
start "Project server (close to stop)" /min python -m http.server 8000
rem Give it a moment to start, then open the site
timeout /t 2 /nobreak >nul
start "" "http://localhost:8000/MainSpeare.html"
