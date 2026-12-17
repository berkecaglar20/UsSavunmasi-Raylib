#!/bin/bash
set -e

echo "=================================================="
echo " Dalga Tabanli Us Savunmasi - macOS Derleyici"
echo "=================================================="

# Homebrew ile raylib kurulu degilse kullaniciya kurulum komutunu goster
if ! brew --prefix raylib >/dev/null 2>&1; then
    echo "[BILGI] raylib kurulu degil. Once su komutu calistirin:"
    echo "  brew install raylib"
    exit 1
fi

RAYLIB_PREFIX=$(brew --prefix raylib)

clang main.c dosya_ve_siralama.c oyun_mantigi.c arayuz_cizim.c \
    -o us_savunmasi \
    -O2 -Wall -Wextra \
    -I"${RAYLIB_PREFIX}/include" \
    -L"${RAYLIB_PREFIX}/lib" \
    -lraylib \
    -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -lm

echo "[BASARILI] us_savunmasi olusturuldu! Oyun baslatiliyor..."
./us_savunmasi
