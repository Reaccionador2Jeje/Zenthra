#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
IMAGE="$ROOT/build/zenthra-0.1.0-x86_64-uefi.img"
[ -s "$IMAGE" ] || { echo "UEFI image missing; build it first." >&2; exit 1; }
find_first() {
    for candidate in "$@"; do
        if [ -f "$candidate" ]; then printf '%s\n' "$candidate"; return 0; fi
    done
    return 1
}
OVMF_CODE=$(find_first /usr/share/OVMF/OVMF_CODE_4M.fd /usr/share/OVMF/OVMF_CODE.fd /usr/share/ovmf/OVMF.fd /usr/share/qemu/OVMF_CODE.fd || true)
OVMF_VARS=$(find_first /usr/share/OVMF/OVMF_VARS_4M.fd /usr/share/OVMF/OVMF_VARS.fd /usr/share/ovmf/OVMF_VARS.fd /usr/share/qemu/OVMF_VARS.fd || true)
[ -n "$OVMF_CODE" ] && [ -n "$OVMF_VARS" ] || { echo "OVMF firmware files not found." >&2; exit 1; }
cp "$OVMF_VARS" "$ROOT/build/OVMF_SMOKE_VARS.fd"
LOG="$ROOT/build/qemu-serial.log"
rm -f "$LOG"
set +e
timeout 20s qemu-system-x86_64 -machine q35 -m 512M \
    -drive if=pflash,format=raw,readonly=on,file="$OVMF_CODE" \
    -drive if=pflash,format=raw,file="$ROOT/build/OVMF_SMOKE_VARS.fd" \
    -drive format=raw,file="$IMAGE" \
    -serial "file:$LOG" -display none -no-reboot -no-shutdown
status=$?
set -e
if [ "$status" -ne 124 ] && [ "$status" -ne 0 ]; then
    echo "QEMU exited unexpectedly with status $status" >&2
    cat "$LOG" 2>/dev/null || true
    exit "$status"
fi
if ! grep -q "ZHK: Genesis bring-up complete" "$LOG"; then
    echo "Kernel handoff was not observed in serial output:" >&2
    cat "$LOG" 2>/dev/null || true
    exit 1
fi
echo "QEMU/OVMF boot smoke test passed."
