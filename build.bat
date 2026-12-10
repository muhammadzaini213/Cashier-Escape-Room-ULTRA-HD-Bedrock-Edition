@echo off
setlocal enabledelayedexpansion

rem build.bat [test^|run]
rem
rem Memakai compiler C++17 yang tersedia:
rem   1. g++ versi >= 7 (punya <optional> dan <filesystem>)
rem   2. MSVC (Visual Studio Build Tools) bila g++ tidak ada / terlalu tua
rem
rem Variabel opsional: OPT (mis. -O0 untuk g++ atau /Od untuk MSVC)

set "CMD=%~1"
if "%CMD%"=="" set "CMD=test"

set "GCC_OPT=%OPT%"
if "%GCC_OPT%"=="" set "GCC_OPT=-O2"
set "CL_OPT=%OPT%"
if "%CL_OPT%"=="" set "CL_OPT=/O2"

if not exist build mkdir build

rem ---------- Pilih compiler ----------
set "USE_MSVC=0"
set "GVER="
for /f "tokens=1 delims=." %%v in ('g++ -dumpversion 2^>nul') do set "GVER=%%v"

if defined GVER (
  if !GVER! GEQ 7 goto use_gcc
  echo [build] g++ versi !GVER! terlalu tua, butuh minimal g++ 7 untuk optional/filesystem.
  echo [build] Mencari MSVC...
) else (
  echo [build] g++ tidak ditemukan, mencari MSVC...
)
goto find_msvc

rem ---------- Jalur g++ ----------
:use_gcc
echo [build] compiler: g++ (versi !GVER!)
set "FILES="
if /I "%CMD%"=="run" (
  for /r src\main %%f in (*.cpp) do set "FILES=!FILES! "%%f""
  g++ -std=c++17 %GCC_OPT% -I src\main !FILES! -o build\app.exe
  if errorlevel 1 exit /b 1
  build\app.exe
  exit /b %errorlevel%
)
for /r src\main %%f in (*.cpp) do (
  if /I not "%%~nxf"=="App.cpp" set "FILES=!FILES! "%%f""
)
for /r src\test %%f in (*.cpp) do set "FILES=!FILES! "%%f""
g++ -std=c++17 %GCC_OPT% -I src\main -I src\test !FILES! -o build\tests.exe
if errorlevel 1 exit /b 1
build\tests.exe
exit /b %errorlevel%

rem ---------- Jalur MSVC ----------
:find_msvc
set "VCVARS="
set "PF86=%ProgramFiles(x86)%"
set "VSWHERE=%PF86%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "!VSWHERE!" (
  for /f "usebackq delims=" %%i in (`"!VSWHERE!" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
    if exist "%%i\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%%i\VC\Auxiliary\Build\vcvars64.bat"
  )
)
if not defined VCVARS (
  for %%d in (
    "!PF86!\Microsoft Visual Studio\2022\BuildTools"
    "!PF86!\Microsoft Visual Studio\2022\Community"
    "!PF86!\Microsoft Visual Studio\2022\Professional"
    "!PF86!\Microsoft Visual Studio\2022\Enterprise"
    "!PF86!\Microsoft Visual Studio\2019\BuildTools"
    "!PF86!\Microsoft Visual Studio\2019\Community"
  ) do (
    if not defined VCVARS if exist "%%~d\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%%~d\VC\Auxiliary\Build\vcvars64.bat"
  )
)
if not defined VCVARS (
  echo [build] ERROR: tidak ada compiler C++17.
  echo [build] Pasang MinGW-w64 g++ ^>= 7 atau Visual Studio Build Tools 2019/2022.
  exit /b 1
)

call "%VCVARS%" >nul
if errorlevel 1 (
  echo [build] ERROR: gagal menyiapkan environment MSVC.
  exit /b 1
)

if not exist build\obj mkdir build\obj
set "FILES="
if /I "%CMD%"=="run" (
  echo [build] compiler: MSVC
  for /r src\main %%f in (*.cpp) do set "FILES=!FILES! "%%f""
  cl /nologo /std:c++17 /EHsc %CL_OPT% /I src\main /Fo:build\obj\ /Fe:build\app.exe !FILES!
  if errorlevel 1 exit /b 1
  build\app.exe
  exit /b %errorlevel%
)

echo [build] compiler: MSVC
for /r src\main %%f in (*.cpp) do (
  if /I not "%%~nxf"=="App.cpp" set "FILES=!FILES! "%%f""
)
for /r src\test %%f in (*.cpp) do set "FILES=!FILES! "%%f""
cl /nologo /std:c++17 /EHsc %CL_OPT% /I src\main /I src\test /Fo:build\obj\ /Fe:build\tests.exe !FILES!
if errorlevel 1 exit /b 1
build\tests.exe
exit /b %errorlevel%
