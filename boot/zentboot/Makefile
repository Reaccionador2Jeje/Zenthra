CC ?= gcc
LD ?= ld
OBJCOPY ?= objcopy
EFI_CFLAGS := -I/usr/include/efi -I/usr/include/efi/x86_64 -I/usr/include/efi/protocol -fpic -ffreestanding -fno-stack-protector -fno-stack-check -fshort-wchar -mno-red-zone -maccumulate-outgoing-args -DEFI_FUNCTION_WRAPPER -Wall -Wextra
EFI_LDS := $(firstword $(wildcard /usr/lib/elf_x86_64_efi.lds /usr/lib/*/elf_x86_64_efi.lds))
EFI_CRT := $(firstword $(wildcard /usr/lib/crt0-efi-x86_64.o /usr/lib/*/crt0-efi-x86_64.o))
EFI_LIB := $(firstword $(wildcard /usr/lib/libefi.a /usr/lib/*/libefi.a))
EFI_LIBDIR := $(patsubst %/,%,$(dir $(EFI_LIB)))
OUT := ../../build/zentboot
.PHONY: all clean
all: $(OUT)/BOOTX64.EFI
$(OUT):
	mkdir -p $@
$(OUT)/zentboot.o: src/zentboot.c | $(OUT)
	@test -n "$(EFI_LDS)" -a -n "$(EFI_CRT)" -a -n "$(EFI_LIB)" || (echo "GNU-EFI development files not found; install gnu-efi" >&2; exit 1)
	$(CC) $(EFI_CFLAGS) -c $< -o $@
$(OUT)/zentboot.so: $(OUT)/zentboot.o
	$(LD) -nostdlib -znocombreloc -T "$(EFI_LDS)" -shared -Bsymbolic "$(EFI_CRT)" $< -L"$(EFI_LIBDIR)" -lefi -lgnuefi -o $@
$(OUT)/BOOTX64.EFI: $(OUT)/zentboot.so
	$(OBJCOPY) -j .text -j .sdata -j .data -j .dynamic -j .dynsym -j .rel -j .rela -j .reloc --target=efi-app-x86_64 $< $@
clean:
	rm -rf $(OUT)
