@echo off
chcp 65001 >nul
set "BUILD=%~dp0build"
pushd "%BUILD%"
"%BUILD%\nexus_app.exe"
popd
echo.
echo Press any key to close...
pause
