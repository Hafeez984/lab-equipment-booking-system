@echo off
echo ===================================================
echo   Lab Equipment System - Starting Server...
echo ===================================================
echo.
echo [1/2] Installing required libraries (if missing)...
call npm install
echo.
echo [2/2] Starting the Backend Server...
echo.
echo   Please open your browser to: http://localhost:3000
echo.
echo   Login IDs:
echo     Student: 1001
echo     Staff:   2001
echo.
echo ===================================================
node server.js
pause
