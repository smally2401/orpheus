#!/usr/bin/env bash
set -euo pipefail

SDL3_VER="${SDL3_VER:-3.4.22}"
SDL3_IMAGE_VER="${SDL3_IMAGE_VER:-3.4.10}"

DEPS_DIR="${DEPS_DIR:-$PWD/deps}"
WORK_DIR="$(mktemp -d)"
trap 'rm -rf "$WORK_DIR"' EXIT

JOBS="$(nproc)"

echo "==> Installing static deps into: $DEPS_DIR"
mkdir -p "$DEPS_DIR"

git clone --depth 1 --branch "release-$SDL3_VER" \
    https://github.com/libsdl-org/SDL.git "$WORK_DIR/SDL"

git clone --depth 1 --branch "release-$SDL3_IMAGE_VER" \
    https://github.com/libsdl-org/SDL_image.git "$WORK_DIR/SDL_image"

cmake -S "$WORK_DIR/SDL" -B "$WORK_DIR/build-sdl3" \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_SHARED_LIBS=OFF \
    -DSDL_SHARED=OFF \
    -DSDL_STATIC=ON \
    -DSDL_TESTS=OFF \
    -DCMAKE_INSTALL_PREFIX="$DEPS_DIR"

cmake --build "$WORK_DIR/build-sdl3" -j"$JOBS"
cmake --install "$WORK_DIR/build-sdl3"

cmake -S "$WORK_DIR/SDL_image" -B "$WORK_DIR/build-sdl3-image" \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_SHARED_LIBS=OFF \
    -DSDL3_DIR="$DEPS_DIR/lib/cmake/SDL3" \
    -DSDLIMAGE_VENDORED=OFF \
    -DSDLIMAGE_AVIF=OFF \
    -DSDLIMAGE_JXL=OFF \
    -DSDLIMAGE_TIF=OFF \
    -DSDLIMAGE_WEBP=OFF \
    -DSDLIMAGE_PNG_LIBPNG=OFF \
    -DCMAKE_INSTALL_PREFIX="$DEPS_DIR"

cmake --build "$WORK_DIR/build-sdl3-image" -j"$JOBS"
cmake --install "$WORK_DIR/build-sdl3-image"

echo "==> Done! Build with:"
echo "    PKG_CONFIG_PATH=\"$DEPS_DIR/lib/pkgconfig:\$PKG_CONFIG_PATH\" make"
