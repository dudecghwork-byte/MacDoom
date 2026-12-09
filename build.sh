#!/bin/bash
# Usage: ./build.sh /path/to/doomgeneric/doomgeneric /path/to/DOOM.WAD
# Needs the Emscripten SDK activated (emcc on PATH). Outputs into this folder.
set -e
SRC="$1"; WAD="$2"; OUT="$(cd "$(dirname "$0")" && pwd)"
[ -d "$SRC" ] && [ -f "$WAD" ] || { echo "usage: $0 <doomgeneric/doomgeneric dir> <DOOM.WAD>"; exit 1; }
cp "$WAD" "$OUT/DOOM.WAD.tmp"; mv "$OUT/DOOM.WAD.tmp" /tmp/DOOM.WAD

FILES=$(ls "$SRC"/*.c | grep -Ev 'doomgeneric_(xlib|sdl|win|linuxvt|soso|sosox|allegro|emscripten)\.c|i_sdl(sound|music)\.c|i_allegro|mus2mid\.c' )
emcc -O2 -I"$SRC" $FILES "$OUT/doomgeneric_wasm.c" \
  -DNORMALUNIX -DLINUX -D_DEFAULT_SOURCE \
  -s ALLOW_MEMORY_GROWTH=1 -s INITIAL_MEMORY=64MB -s ENVIRONMENT=web \
  --preload-file /tmp/DOOM.WAD@/DOOM.WAD \
  -o "$OUT/doom.js"
echo "Built doom.js / doom.wasm / doom.data in $OUT"
