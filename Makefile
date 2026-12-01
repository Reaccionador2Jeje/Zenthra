SHELL := /bin/sh
.PHONY: all bootloader kernel image run check clean help
all: bootloader kernel
bootloader:
	$(MAKE) -C boot/zentboot
kernel:
	$(MAKE) -C kernel/zhk
image: all
	sh ./scripts/build-image.sh
run: image
	sh ./scripts/run-qemu.sh
check:
	sh ./scripts/check-source.sh
clean:
	$(MAKE) -C boot/zentboot clean
	$(MAKE) -C kernel/zhk clean
	rm -rf build
help:
	@printf '%s\n' 'make all    Build ZentBoot and ZHK' 'make image  Build UEFI FAT image' 'make run    Boot in QEMU/OVMF' 'make check  Run source checks' 'make clean  Remove build output'
