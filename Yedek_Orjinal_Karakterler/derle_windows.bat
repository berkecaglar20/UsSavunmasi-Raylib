@echo off
echo ==================================================
echo  Dalga Tabanli Us Savunmasi - Windows Derleyici
echo  Ortam: MinGW-w64 GCC + raylib 5.x (C:\raylib)
echo ==================================================

REM Raylib'in standart lab kurulum yolu: C:\raylib\w64devkit\bin veya sistem PATH'indeki gcc
if exist "C:\raylib\w64devkit\bin\gcc.exe" (
    set "PATH=C:\raylib\w64devkit\bin;%PATH%"
)

REM C:\raylib\raylib\src veya C:\raylib\include yolunu otomatik sec
set "INC_DIR=C:\raylib\include"
set "LIB_DIR=C:\raylib\lib"
if exist "C:\raylib\raylib\src\raylib.h" (
    set "INC_DIR=C:\raylib\raylib\src"
    set "LIB_DIR=C:\raylib\raylib\src"
)

gcc main.c dosya_ve_siralama.c oyun_mantigi.c arayuz_cizim.c -o us_savunmasi.exe -O2 -Wall -Wextra -I"%INC_DIR%" -L"%LIB_DIR%" -lraylib -lopengl32 -lgdi32 -lwinmm -lm

if %errorlevel% neq 0 (
    echo.
    echo [HATA] Derleme basarisiz oldu! C:\raylib yolunu kontrol edin.
    pause
    exit /b 1
)

echo.
echo [BASARILI] us_savunmasi.exe olusturuldu! Oyun baslatiliyor...
us_savunmasi.exe
