@echo off
cd /d "%~dp0"
echo ==================================================
echo  Kale Savunmasi - Tek Tikla Derle ve Baslat
echo ==================================================

if exist "C:\raylib\w64devkit\bin\gcc.exe" (
    set "PATH=C:\raylib\w64devkit\bin;%PATH%"
)

set "INC_DIR=C:\raylib\include"
set "LIB_DIR=C:\raylib\lib"
if exist "C:\raylib\raylib\src\raylib.h" (
    set "INC_DIR=C:\raylib\raylib\src"
    set "LIB_DIR=C:\raylib\raylib\src"
)

gcc kale_savunmasi.c -o kale_savunmasi.exe -O2 -Wall -Wextra -I"%INC_DIR%" -L"%LIB_DIR%" -lraylib -lopengl32 -lgdi32 -lwinmm -lm

if %errorlevel% neq 0 (
    echo.
    echo [HATA] Derleme basarisiz oldu!
    echo C:\raylib ve MinGW GCC kurulu oldugundan emin olun.
    pause
    exit /b 1
)

echo.
echo [BASARILI] Oyun baslatiliyor...
kale_savunmasi.exe
