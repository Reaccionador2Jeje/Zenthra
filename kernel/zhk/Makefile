CC ?= gcc
LD ?= ld
CFLAGS := -std=c11 -O2 -Wall -Wextra -Werror -ffreestanding -fno-stack-protector -fno-pic -fno-pie -fno-asynchronous-unwind-tables -fno-unwind-tables -mno-red-zone -mcmodel=small -m64 -Iinclude
OUT := ../../build/zhk
.PHONY: all clean
all: $(OUT)/kernel.elf
$(OUT):
	mkdir -p $@
$(OUT)/entry.o: src/entry.S | $(OUT)
	$(CC) -m64 -ffreestanding -c $< -o $@
$(OUT)/kernel.o: src/kernel.c include/boot_info.h include/memory.h include/hal/arch.h | $(OUT)
	$(CC) $(CFLAGS) -c $< -o $@
$(OUT)/memory.o: src/memory.c include/memory.h | $(OUT)
	$(CC) $(CFLAGS) -c $< -o $@
$(OUT)/kernel.elf: $(OUT)/entry.o $(OUT)/kernel.o $(OUT)/memory.o linker.ld
	$(LD) -nostdlib -z max-page-size=0x1000 -T linker.ld -Map $(OUT)/kernel.map $(OUT)/entry.o $(OUT)/kernel.o $(OUT)/memory.o -o $@
clean:
	rm -rf $(OUT)
