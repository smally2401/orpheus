#!/usr/bin/env bash
set -euo pipefail

VERSION="${1:-0.2.0-dev}"
STAGE_DIR="$PWD/dist/orpheus"
OUT_ZIP="$PWD/dist/orpheus-${VERSION}-windows-amd64.zip"

if [[ "${MSYSTEM:-}" != "UCRT64" ]]; then
    echo "Error: run this script from the MSYS2 UCRT64 shell." >&2
    exit 1
fi

echo "==> Installing MSYS2 build dependencies..."
pacman -S --needed --noconfirm \
    git \
    make \
    zip \
    mingw-w64-ucrt-x86_64-gcc \
    mingw-w64-ucrt-x86_64-pkgconf \
    mingw-w64-ucrt-x86_64-sdl3 \
    mingw-w64-ucrt-x86_64-sdl3-image \
    mingw-w64-ucrt-x86_64-glib2 \
    mingw-w64-ucrt-x86_64-lua54 \
    mingw-w64-ucrt-x86_64-fontconfig \
    mingw-w64-ucrt-x86_64-mdbook

echo "==> Building and staging orpheus into $STAGE_DIR..."
rm -rf "$STAGE_DIR" "$OUT_ZIP"
make APPDIR="$STAGE_DIR" install

echo "==> Creating $OUT_ZIP..."
(
    cd "$STAGE_DIR"
    zip -r "$OUT_ZIP" bin etc book examples LICENSE
)

echo "==> Done!"