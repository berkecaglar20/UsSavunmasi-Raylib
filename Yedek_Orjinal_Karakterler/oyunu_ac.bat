@echo off
cd /d "%~dp0"
echo ==================================================
echo  Kale Savunmasi (Orjinal Karakterler) - Baslat
echo ==================================================

if not exist "main.c" (
    echo [HATA] main.c bu klasorde bulunamadi!
    echo oyunu_ac.bat dosyasini tek basina baska yere tasimayin.
    pause
    exit /b 1
)

if exist "C:\raylib\w64devkit\bin\gcc.exe" (
    set "PATH=C:\raylib\w64devkit\bin;%PATH%"
) else if exist "C:\msys64\ucrt64\bin\gcc.exe" (
    set "PATH=C:\msys64\ucrt64\bin;%PATH%"
) else if exist "C:\msys64\mingw64\bin\gcc.exe" (
    set "PATH=C:\msys64\mingw64\bin;%PATH%"
)

where gcc >nul 2>&1
if %errorlevel% neq 0 (
    echo [HATA] GCC derleyicisi bulunamadi!
    echo Raylib Windows kurulumunu https://www.raylib.com adresinden indirip C:\raylib yoluna kurun.
    pause
    exit /b 1
)

set "INC_FLAG="
set "LIB_FLAG="
if exist "C:\raylib\raylib\src\raylib.h" (
    set "INC_FLAG=-IC:\raylib\raylib\src"
    set "LIB_FLAG=-LC:\raylib\raylib\src"
) else if exist "C:\raylib\include\raylib.h" (
    set "INC_FLAG=-IC:\raylib\include"
    set "LIB_FLAG=-LC:\raylib\lib"
)

gcc main.c dosya_ve_siralama.c oyun_mantigi.c arayuz_cizim.c -o us_savunmasi.exe -O2 -Wall -Wextra %INC_FLAG% %LIB_FLAG% -lraylib -lopengl32 -lgdi32 -lwinmm -lm

if %errorlevel% neq 0 (
    echo.
    echo [HATA] Derleme basarisiz oldu!
    pause
    exit /b 1
)

echo.
echo [BASARILI] Oyun baslatiliyor...
us_savunmasi.exe
