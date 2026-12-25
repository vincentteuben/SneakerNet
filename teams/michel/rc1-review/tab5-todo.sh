#!/bin/sh
# POCKETOS=/path/to/PocketOS sh tab5-todo.sh
# Host simulation with the Tab5 settings, not a device test. Writes only in a temporary directory.
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "${POCKETOS:?set POCKETOS to a PocketOS checkout}"
OUT=$(mktemp -d); trap 'rm -rf "$OUT"' EXIT
# Take the storage functions verbatim from the Tab5 provider.
sed -n '/^struct UsbGuard {/,/^void serial_write/p' src/platform/tab5_native/main/platform.cpp | sed '$d' > "$OUT/tab5_storage_verbatim.inc"
ROOT=.; . ./src/sources.sh
for f in $POCKETOS_ALL_SOURCES $POCKETOS_APP_SOURCES "$HERE/tab5_todo.cpp"; do echo "$f"; done |
    CARD="$OUT/card" OUT="$OUT" xargs -P "$(getconf _NPROCESSORS_ONLN)" -I{} sh -c '
        g++ -std=c++17 -O0 -DRC1_CARD="\"$CARD\"" -Isrc -Isrc/platform/tab5_native -I"$OUT" -c "$1" -o "$OUT/$(echo "$1" | tr /. __).o"' _ {}
g++ "$OUT"/*.o -o "$OUT/run"
fresh() { rm -rf "$OUT/card"; mkdir "$OUT/card"; }
fresh; "$OUT/run" card-empty; "$OUT/run" card-restart
fresh; "$OUT/run" nocard
fresh; "$OUT/run" control-empty; "$OUT/run" control-restart
