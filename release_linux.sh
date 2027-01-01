#!/usr/bin/env bash
set -euo pipefail

VERSION="${1:-0.2.0-dev}"
DEPS_DIR="${DEPS_DIR:-$PWD/deps}"
STAGE_DIR="$PWD/dist/orpheus"
OUT_TAR="$PWD/dist/orpheus-${VERSION}-linux-amd64.tar.gz"

if [[ ! -d "$DEPS_DIR/lib/pkgconfig" ]]; then
    echo "Error: static deps not found at $DEPS_DIR (run ./build_deps.sh first)." >&2
    exit 1
fi

export PKG_CONFIG_PATH="$DEPS_DIR/lib/pkgconfig:/usr/local/lib/pkgconfig:${PKG_CONFIG_PATH:-}"
export PATH="$HOME/.cargo/bin:$PATH"

echo "==> Building and staging orpheus into $STAGE_DIR..."
rm -rf "$STAGE_DIR" "$OUT_TAR"
make
make DESTDIR="$STAGE_DIR" PREFIX="" install

echo "==> Creating $OUT_TAR..."
mkdir -p "$(dirname "$OUT_TAR")"
tar -czf "$OUT_TAR" -C "$STAGE_DIR" bin share

echo "==> Done!"
