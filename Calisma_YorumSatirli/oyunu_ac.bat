@echo off
cd /d "%~dp0"
echo ==================================================
echo  Kale Savunmasi - Tek Tikla Derle ve Baslat
echo ==================================================

if not exist "kale_savunmasi.c" (
    echo [HATA] kale_savunmasi.c bu klasorde bulunamadi!
    echo oyunu_ac.bat dosyasini tek basina baska yere tasimayin.
    echo Klasorun icinde calistirin veya kisayol olusturun.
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

gcc kale_savunmasi.c -o kale_savunmasi.exe -O2 -Wall -Wextra %INC_FLAG% %LIB_FLAG% -lraylib -lopengl32 -lgdi32 -lwinmm -lm

if %errorlevel% neq 0 (
    echo.
    echo [HATA] Derleme basarisiz oldu!
    echo C:\raylib veya MSYS2 raylib kurulumunu kontrol edin.
    pause
    exit /b 1
)

echo.
echo [BASARILI] Oyun baslatiliyor...
kale_savunmasi.exe
