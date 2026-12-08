@echo off
rem Build Template.sln (Debug x64) and run the game from the project folder.
setlocal
cd /d "%~dp0"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "MSBUILD="
rem Prefer VS 2022 (v143 toolset), fall back to any installed MSBuild.
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -products * -version [17.0^,18.0^) -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do if not defined MSBUILD set "MSBUILD=%%i"
if not defined MSBUILD for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do if not defined MSBUILD set "MSBUILD=%%i"
if not defined MSBUILD (
    echo MSBuild not found. Install Visual Studio 2022 with "Desktop development with C++".
    exit /b 1
)

"%MSBUILD%" Template.sln /p:Configuration=Debug /p:Platform=x64 /v:minimal /nologo
if errorlevel 1 (
    echo Build failed.
    exit /b 1
)
if /i "%~1"=="build" exit /b 0

"x64\Debug\Template.exe"
