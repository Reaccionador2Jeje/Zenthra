#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
command -v mkfs.fat >/dev/null 2>&1 || { echo "Install dosfstools (mkfs.fat)." >&2; exit 1; }
command -v mmd >/dev/null 2>&1 || { echo "Install mtools (mmd)." >&2; exit 1; }
command -v mcopy >/dev/null 2>&1 || { echo "Install mtools (mcopy)." >&2; exit 1; }
IMAGE="$ROOT/build/zenthra-0.1.0-x86_64-uefi.img"
mkdir -p "$ROOT/build"
rm -f "$IMAGE"
dd if=/dev/zero of="$IMAGE" bs=1M count=64 status=none
mkfs.fat -F 32 "$IMAGE" >/dev/null
mmd -i "$IMAGE" ::/EFI
mmd -i "$IMAGE" ::/EFI/BOOT
mmd -i "$IMAGE" ::/EFI/ZENTHRA
mcopy -i "$IMAGE" "$ROOT/build/zentboot/BOOTX64.EFI" ::/EFI/BOOT/BOOTX64.EFI
mcopy -i "$IMAGE" "$ROOT/build/zhk/kernel.elf" ::/EFI/ZENTHRA/KERNEL.ELF
echo "Created $IMAGE"
