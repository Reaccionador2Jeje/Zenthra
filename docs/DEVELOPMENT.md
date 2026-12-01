# Development guide

## Dependencies (Debian / Ubuntu)

```sh
sudo apt update
sudo apt install build-essential binutils gnu-efi qemu-system-x86 ovmf dosfstools mtools
```

## Build and run

```sh
make clean
make check
make all
make image
make run
```

The bootloader Makefile searches common `/usr/lib` locations for GNU-EFI headers, linker script, startup object and libraries. Adjust those paths if your distribution packages GNU-EFI elsewhere.

QEMU serial output should include ZentBoot's load messages and ZHK's boot-contract validation. OVMF firmware paths can be overridden with `OVMF_CODE` and `OVMF_VARS_TEMPLATE`.

The generated FAT image contains `EFI/BOOT/BOOTX64.EFI` and `EFI/ZENTHRA/KERNEL.ELF`.

This is an x86_64 UEFI bring-up only. Scheduler, userspace, persistent storage driver, networking, GUI and other CPU ports are not implemented yet.
