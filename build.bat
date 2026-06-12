@echo off
setlocal EnableDelayedExpansion

set "PROJ_DIR=%~dp0"
set "VS_PATH=C:\Program Files\Microsoft Visual Studio\18\Community"
set "VCVARS=%VS_PATH%\VC\Auxiliary\Build\vcvars64.bat"
set "CMAKE=%VS_PATH%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
set "BUILD_DIR=%PROJ_DIR%build"

echo ========================================
echo  DataPersistence - Build ^& Run
echo ========================================

if not exist "%VCVARS%" (
    echo [ERR] Visual Studio not found.
    echo       %VCVARS%
    pause & exit /b 1
)

echo [1/3] Setting up MSVC environment...
call "%VCVARS%" > nul 2>&1

echo [2/3] Configuring CMake...
"%CMAKE%" -B "%BUILD_DIR%" -S "%PROJ_DIR%" -G "NMake Makefiles"
if %ERRORLEVEL% neq 0 (
    echo [ERR] CMake configure failed.
    pause & exit /b 1
)

echo [3/3] Building...
"%CMAKE%" --build "%BUILD_DIR%"
if %ERRORLEVEL% neq 0 (
    echo [ERR] Build failed.
    pause & exit /b 1
)

echo.
echo ========================================
echo  Build OK. Launching...
echo ========================================
echo.

cd /d "%BUILD_DIR%"
DataPersistence.exe

echo.
pause
