#!/usr/bin/env bash
set -euo pipefail

OS="$(uname -s)"

if [ "$OS" = "Darwin" ]; then
    if ! xcode-select -p >/dev/null 2>&1; then
        echo "[Setup] Instalowanie Xcode Command Line Tools..."
        xcode-select --install || true
        echo "Dokoncz instalacje w oknie Apple, a nastepnie uruchom ./compile.sh ponownie."
        exit 1
    fi

    if ! command -v cmake >/dev/null 2>&1 || ! command -v git >/dev/null 2>&1; then
        if ! command -v brew >/dev/null 2>&1; then
            echo "[Setup] Instalowanie Homebrew..."
            /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
            if [ -x /opt/homebrew/bin/brew ]; then
                eval "$(/opt/homebrew/bin/brew shellenv)"
            elif [ -x /usr/local/bin/brew ]; then
                eval "$(/usr/local/bin/brew shellenv)"
            fi
        fi

        echo "[Setup] Instalowanie cmake i git przez Homebrew..."
        brew install cmake git
    fi
elif [ "$OS" = "Linux" ]; then
    NEED_INSTALL=0
    if ! command -v cmake >/dev/null 2>&1 || ! command -v git >/dev/null 2>&1 || ! command -v cc >/dev/null 2>&1; then
        NEED_INSTALL=1
    fi

    if [ "$NEED_INSTALL" = "1" ] || [ ! -f /usr/include/X11/Xlib.h ]; then
        if command -v apt-get >/dev/null 2>&1; then
            echo "[Setup] Instalowanie zaleznosci (apt)..."
            sudo apt-get update
            sudo apt-get install -y build-essential cmake git \
                libasound2-dev libx11-dev libxrandr-dev libxi-dev \
                libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev \
                libxinerama-dev libwayland-dev libxkbcommon-dev
        elif command -v dnf >/dev/null 2>&1; then
            echo "[Setup] Instalowanie zaleznosci (dnf)..."
            sudo dnf install -y gcc cmake git alsa-lib-devel mesa-libGL-devel \
                libX11-devel libXrandr-devel libXi-devel libXcursor-devel \
                libXinerama-devel wayland-devel libxkbcommon-devel
        elif command -v pacman >/dev/null 2>&1; then
            echo "[Setup] Instalowanie zaleznosci (pacman)..."
            sudo pacman -S --needed --noconfirm base-devel cmake git alsa-lib \
                mesa libx11 libxrandr libxi libxcursor libxinerama wayland libxkbcommon
        else
            echo "Brak obslugiwanego menedzera pakietow. Zainstaluj recznie: gcc, cmake, git oraz naglowki X11/OpenGL/ALSA."
            exit 1
        fi
    fi
else
    echo "Nieobslugiwany system: $OS"
    exit 1
fi

cmake -B build
cmake --build build

if [ -x "./build/tetris" ]; then
    ./build/tetris
else
    echo "Nie znaleziono pliku wykonywalnego ./build/tetris"
    exit 1
fi
