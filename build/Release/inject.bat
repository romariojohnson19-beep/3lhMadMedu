@echo off
cd /d "%~dp0"
echo 3leghorse Menu Injector
echo ======================
echo Make sure GTA V is running before proceeding!
echo.
pause
injector.exe inject "GTA5.exe" "C:\Users\ASZIAM\3leghorse-new\build\Release\YimMenu.dll"
echo.
echo Injection complete! Press any key to exit.
pause >nul