@echo off
chcp 65001 >nul
setlocal EnableDelayedExpansion
set "ROOT=%~dp0"
set "BUILD=%ROOT%build"
if not exist "%BUILD%" mkdir "%BUILD%"

set "ZIG="
for /f "delims=" %%i in ('py -c "import ziglang,os;print(os.path.join(os.path.dirname(ziglang.__file__),'zig.exe'))" 2^>nul') do set "ZIG=%%i"

set "CXX="
if not "%ZIG%"=="" if exist "%ZIG%" set "CXX=%ZIG% c++"
if "%CXX%"=="" (
    for /f "delims=" %%i in ('where g++ 2^>nul') do set "CXX=%%i"
)

if "%CXX%"=="" (
    echo Compiler not found
    pause
    exit /b 1
)

set "SRCS="
for /r "%ROOT%src" %%f in (*.cpp) do set "SRCS=!SRCS! "%%f""

%CXX% -std=c++17 -I "%ROOT%include" %SRCS% -o "%BUILD%\nexus_app.exe"
if errorlevel 1 (
    echo Build failed
    pause
    exit /b 1
)

pushd "%BUILD%"
"%BUILD%\nexus_app.exe"
set "RC=%ERRORLEVEL%"
popd

echo.
echo Press any key to close...
pause
exit /b %RC%
