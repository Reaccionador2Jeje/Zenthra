#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
test -f README.md
test -f boot/zentboot/src/zentboot.c
test -f kernel/zhk/src/kernel.c
test -f kernel/zhk/src/entry.S
test -f kernel/zhk/linker.ld
test -f kernel/zhk/include/boot_info.h
test -f filesystem/zenthrafS/include/zenthrafS_format.h
grep -q 'ZHK_BOOT_MAGIC' kernel/zhk/include/boot_info.h
grep -q 'ExitBootServices' boot/zentboot/src/zentboot.c
grep -q 'PT_LOAD' boot/zentboot/src/zentboot.c
grep -q 'ZENTHRAFS_BLOCK_SIZE 4096u' filesystem/zenthrafS/include/zenthrafS_format.h
echo "Zenthra source checks passed."
