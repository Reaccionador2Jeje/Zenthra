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
test -f kernel/zhk/include/memory.h
test -f kernel/zhk/include/hal/arch.h
test -f kernel/zhk/src/memory.c
test -f filesystem/zenthrafS/include/zenthrafS_format.h
grep -q 'ZHK_BOOT_MAGIC' kernel/zhk/include/boot_info.h
grep -q 'zhk_pmm_init' kernel/zhk/src/memory.c
grep -q 'zhk_pmm_alloc_page' kernel/zhk/src/memory.c
grep -q 'zhk_pmm_free_page' kernel/zhk/src/memory.c
grep -q 'ExitBootServices' boot/zentboot/src/zentboot.c
grep -q 'PT_LOAD' boot/zentboot/src/zentboot.c
grep -q 'ZENTHRAFS_BLOCK_SIZE 4096u' filesystem/zenthrafS/include/zenthrafS_format.h
echo "Zenthra source checks passed."
