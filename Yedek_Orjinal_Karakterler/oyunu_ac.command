#!/bin/bash

SCRIPT_PATH="$0"
while [ -L "$SCRIPT_PATH" ]; do
    LINK_TARGET=$(readlink "$SCRIPT_PATH")
    case "$LINK_TARGET" in
        /*) SCRIPT_PATH="$LINK_TARGET" ;;
        *) SCRIPT_PATH="$(dirname "$SCRIPT_PATH")/$LINK_TARGET" ;;
    esac
done
cd "$(dirname "$SCRIPT_PATH")" || exit 1

export PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"

echo "=================================================="
echo " Kale Savunmasi (Orjinal Karakterler) - Mac"
echo "=================================================="

if [ ! -f "main.c" ]; then
    echo "[HATA] main.c bu klasorde bulunamadi!"
    echo "oyunu_ac.command dosyasini tek basina baska yere tasimayin."
    read -n 1 -s -r -p "Kapatmak icin bir tusa basin..."
    echo ""
    exit 1
fi

if ! command -v clang >/dev/null 2>&1; then
    echo "[HATA] clang derleyicisi kurulu degil. Kurmak icin: xcode-select --install"
    read -n 1 -s -r -p "Kapatmak icin bir tusa basin..."
    echo ""
    exit 1
fi

RAYLIB_PREFIX=""
if command -v brew >/dev/null 2>&1 && brew --prefix raylib >/dev/null 2>&1; then
    RAYLIB_PREFIX=$(brew --prefix raylib)
elif [ -d "/opt/homebrew/opt/raylib" ]; then
    RAYLIB_PREFIX="/opt/homebrew/opt/raylib"
elif [ -d "/usr/local/opt/raylib" ]; then
    RAYLIB_PREFIX="/usr/local/opt/raylib"
fi

if [ -z "$RAYLIB_PREFIX" ]; then
    echo "[HATA] raylib kurulu degil. Kurmak icin: brew install raylib"
    read -n 1 -s -r -p "Kapatmak icin bir tusa basin..."
    echo ""
    exit 1
fi

clang main.c dosya_ve_siralama.c oyun_mantigi.c arayuz_cizim.c \
    -o us_savunmasi \
    -O2 -Wall -Wextra \
    -I"${RAYLIB_PREFIX}/include" \
    -L"${RAYLIB_PREFIX}/lib" \
    -lraylib \
    -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -lm

if [ $? -ne 0 ]; then
    echo "[HATA] Derleme basarisiz oldu!"
    read -n 1 -s -r -p "Kapatmak icin bir tusa basin..."
    echo ""
    exit 1
fi

echo "[BASARILI] Oyun baslatiliyor..."
./us_savunmasi
