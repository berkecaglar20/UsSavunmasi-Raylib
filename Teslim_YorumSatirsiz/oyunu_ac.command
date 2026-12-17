#!/bin/bash
set -e

cd "$(dirname "$0")"
export PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"

echo "=================================================="
echo " Kale Savunmasi - Tek Tikla Derle ve Baslat (Mac)"
echo "=================================================="

if ! command -v brew >/dev/null 2>&1 || ! brew --prefix raylib >/dev/null 2>&1; then
    echo "[HATA] Homebrew veya raylib kurulu degil."
    echo "Kurmak icin terminale yazin: brew install raylib"
    read -n 1 -s -r -p "Kapatmak icin bir tusa basin..."
    exit 1
fi

RAYLIB_PREFIX=$(brew --prefix raylib)

clang kale_savunmasi.c \
    -o kale_savunmasi \
    -O2 -Wall -Wextra \
    -I"${RAYLIB_PREFIX}/include" \
    -L"${RAYLIB_PREFIX}/lib" \
    -lraylib \
    -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -lm

echo "[BASARILI] Oyun baslatiliyor..."
./kale_savunmasi
