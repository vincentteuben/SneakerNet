#!/bin/sh
# POCKETOS=/path/to/PocketOS sh rv32.sh WORKDIR
# First: sh build.sh rv32-budget toolchain && sh build.sh rv32-budget count HELLO
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
R=$(CDPATH= cd -- "${POCKETOS:?set POCKETOS to a PocketOS checkout}" && pwd)
mkdir -p "$1"; B=$(CDPATH= cd -- "$1" && pwd); T=$R/src/platform/rv32_budget; SRC=$T/build/tab5-720x1280
cp "$SRC"/*.o "$B/"; rm "$B"/*budget_budget_cpp.o; cd "$R"
C=$(grep -- '-c src/platform/rv32_budget/budget.cpp' "$SRC/commands" | sed 's# -c src/platform/rv32_budget/budget.cpp.*##')
P=${C%% *}
$C -I"$HERE" -c "$HERE/bench.cpp" -o "$B/bench.o"
"$P" -march=rv32imafc_zicsr_zifencei -mabi=ilp32f -fno-rtti -nostartfiles -nostdlib++ -T "$T/machine.ld" -Wl,--gc-sections -Wl,--no-warn-rwx-segments "$B"/*.o -lm -o "$B/bench.elf"
qemu-system-riscv32 -M virt -m 256 -icount shift=0 -display none -serial none -monitor none -bios none -chardev "file,id=budget,path=$B/out.tsv" -semihosting-config enable=on,target=native,chardev=budget,arg=budget -kernel "$B/bench.elf" </dev/null
cat "$B/out.tsv"
