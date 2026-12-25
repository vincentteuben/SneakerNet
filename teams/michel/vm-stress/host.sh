#!/bin/sh
# POCKETOS=/path/to/PocketOS sh host.sh bench|stress OUT [extra compiler flags]
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
R=$(CDPATH= cd -- "${POCKETOS:?set POCKETOS to a PocketOS checkout}" && pwd)
S=$HERE/$1.cpp; OUT=$2; shift 2
case "$OUT" in /*) ;; *) OUT=$PWD/$OUT ;; esac
OBJ=$OUT.obj; mkdir -p "$OBJ"; cd "$R"; ROOT=.; . ./src/sources.sh
F="-std=c++17 -O2 -g -DPOCKETOS_CONTRACT_BACKENDS=1 -DPOCKET_OS_APP_ALARM=1 -DPOCKETOS_GRAPHICS_RETAINED_REGIONS=1 -DPOCKETOS_GRAPHICS_GLYPH_CACHE_SLOTS=64 -DPOCKETOS_GRAPHICS_GLYPH_CACHE_EDGE=48 -DPOCKETOS_GRAPHICS_LARGE_GLYPH_CACHE_SLOTS=16 -Isrc -Isrc/platform/linux_sdl -I$HERE $*"
for f in $POCKETOS_ALL_SOURCES $POCKETOS_APP_SOURCES; do
    printf '%s\0' "${CXX:-clang++} $F -c $f -o $OBJ/o$(echo "$f" | tr / _).o"
done | xargs -0 -P "$(getconf _NPROCESSORS_ONLN)" -I{} sh -c '{}'
${CXX:-clang++} $F "$S" "$OBJ"/*.o -o "$OUT"
