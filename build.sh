#!/usr/bin/env bash
set -euo pipefail

: "${RAYLIB_PATH:?Set RAYLIB_PATH in ~/.bashrc first}"

GAME_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTPUT=$GAME_DIR/netblaster

COMPILER_FLAGS=(-std=c++17 -O2 -flto -ffast-math -march=native)

cd "$GAME_DIR"

g++ "${COMPILER_FLAGS[@]}" \
    -DPERF_MEASURE \
    -I"$RAYLIB_PATH/include" \
    -I"$GAME_DIR/include" \
    src/main.cpp src/game.cpp src/bullets.cpp src/game_camera.cpp \
    src/net.cpp src/overlay.cpp src/player.cpp src/utils.cpp \
    -o "$OUTPUT" \
    "$RAYLIB_PATH/lib/libraylib.a" \
    -lGL -lm -lpthread -ldl -lrt -lX11

exec "$OUTPUT" "$@"
