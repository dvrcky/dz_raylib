#!/usr/bin/env bash
# Нативная сборка highway под Linux.
# Если запущено вне `nix develop`, скрипт сам перезайдёт в дефолтный devShell.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

if [ -z "${HIGHWAY_LINUX_DEV:-}" ] && command -v nix >/dev/null 2>&1; then
    exec nix develop "$SCRIPT_DIR" -c bash "$SCRIPT_DIR/build.sh" "$@"
fi

cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

./build/bin/highway
