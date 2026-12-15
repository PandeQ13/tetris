@echo off
setlocal EnableExtensions EnableDelayedExpansion

set "NEED_PATH_REFRESH=0"

where git >nul 2>nul
if errorlevel 1 (
    echo [Setup] Instalowanie Git...
    winget install --id Git.Git -e --accept-source-agreements --accept-package-agreements
    if errorlevel 1 (
        echo Blad instalacji Git. Zainstaluj Git recznie i uruchom ponownie.
        pause
        exit /b 1
    )
    set "NEED_PATH_REFRESH=1"
)

where cmake >nul 2>nul
if errorlevel 1 (
    echo [Setup] Instalowanie CMake...
    winget install --id Kitware.CMake -e --accept-source-agreements --accept-package-agreements
    if errorlevel 1 (
        echo Blad instalacji CMake. Zainstaluj CMake recznie i uruchom ponownie.
        pause
        exit /b 1
    )
    set "NEED_PATH_REFRESH=1"
)

set "HAS_VS=0"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" (
    for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath 2^>nul`) do (
        if not "%%i"=="" set "HAS_VS=1"
    )
)

where cl >nul 2>nul
if not errorlevel 1 set "HAS_VS=1"

set "HAS_GCC=0"
where gcc >nul 2>nul
if not errorlevel 1 set "HAS_GCC=1"

if "%HAS_VS%"=="0" if "%HAS_GCC%"=="0" (
    echo [Setup] Brak kompilatora C. Instalowanie WinLibs ^(GCC + MinGW^)...
    winget install --id BrechtSanders.WinLibs.POSIX.UCRT -e --accept-source-agreements --accept-package-agreements
    if errorlevel 1 (
        echo Blad instalacji kompilatora. Zainstaluj Visual Studio C++ lub WinLibs recznie.
        pause
        exit /b 1
    )
    set "NEED_PATH_REFRESH=1"
)

if "%NEED_PATH_REFRESH%"=="1" (
    for /f "usebackq delims=" %%p in (`powershell -NoProfile -Command "[Environment]::GetEnvironmentVariable('Path','Machine') + ';' + [Environment]::GetEnvironmentVariable('Path','User')"`) do set "PATH=%%p"
)

set "CMAKE_GEN_ARGS="
if "%HAS_VS%"=="0" (
    where ninja >nul 2>nul
    if not errorlevel 1 (
        set "CMAKE_GEN_ARGS=-G Ninja"
    ) else (
        where mingw32-make >nul 2>nul
        if not errorlevel 1 set CMAKE_GEN_ARGS=-G "MinGW Makefiles"
    )
)

cmake -B build %CMAKE_GEN_ARGS%
if errorlevel 1 (
    pause
    exit /b %errorlevel%
)

cmake --build build
if errorlevel 1 (
    pause
    exit /b %errorlevel%
)

if exist "build\Debug\tetris.exe" (
    "build\Debug\tetris.exe"
) else if exist "build\Release\tetris.exe" (
    "build\Release\tetris.exe"
) else if exist "build\tetris.exe" (
    "build\tetris.exe"
) else (
    echo Nie znaleziono pliku tetris.exe w katalogu build.
    pause
    exit /b 1
)
