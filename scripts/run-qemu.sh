#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
IMAGE="$ROOT/build/zenthra-0.1.0-x86_64-uefi.img"
[ -f "$IMAGE" ] || { echo "Image missing; run 'make image' first." >&2; exit 1; }
find_first() {
    for candidate in "$@"; do
        if [ -f "$candidate" ]; then printf '%s\n' "$candidate"; return 0; fi
    done
    return 1
}
OVMF_CODE=${OVMF_CODE:-$(find_first /usr/share/OVMF/OVMF_CODE_4M.fd /usr/share/OVMF/OVMF_CODE.fd /usr/share/ovmf/OVMF.fd /usr/share/qemu/OVMF_CODE.fd || true)}
OVMF_VARS_TEMPLATE=${OVMF_VARS_TEMPLATE:-$(find_first /usr/share/OVMF/OVMF_VARS_4M.fd /usr/share/OVMF/OVMF_VARS.fd /usr/share/ovmf/OVMF_VARS.fd /usr/share/qemu/OVMF_VARS.fd || true)}
[ -n "$OVMF_CODE" ] && [ -f "$OVMF_CODE" ] || { echo "OVMF_CODE not found; set OVMF_CODE." >&2; exit 1; }
[ -n "$OVMF_VARS_TEMPLATE" ] && [ -f "$OVMF_VARS_TEMPLATE" ] || { echo "OVMF_VARS_TEMPLATE not found; set OVMF_VARS_TEMPLATE." >&2; exit 1; }
cp "$OVMF_VARS_TEMPLATE" "$ROOT/build/OVMF_VARS.fd"
exec qemu-system-x86_64 -machine q35 -m 512M \
  -drive if=pflash,format=raw,readonly=on,file="$OVMF_CODE" \
  -drive if=pflash,format=raw,file="$ROOT/build/OVMF_VARS.fd" \
  -drive format=raw,file="$IMAGE" -serial stdio -display none -no-reboot -no-shutdown
