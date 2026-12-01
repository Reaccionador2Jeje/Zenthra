#include <efi.h>
#include <efilib.h>
#include <stdint.h>

#define ZHK_BOOT_MAGIC 0x5A484B424F4F5431ULL
#define MAX_KERNEL_BYTES (32U * 1024U * 1024U)
#define KERNEL_PATH L"\\EFI\\ZENTHRA\\KERNEL.ELF"
#define ELFCLASS64 2
#define ELFDATA2LSB 1
#define EV_CURRENT 1
#define ET_EXEC 2
#define EM_X86_64 62
#define PT_LOAD 1
#define PF_X 1
#define PAGE_SIZE 4096ULL

typedef struct {
    unsigned char ident[16];
    uint16_t type, machine;
    uint32_t version;
    uint64_t entry, phoff, shoff;
    uint32_t flags;
    uint16_t ehsize, phentsize, phnum, shentsize, shnum, shstrndx;
} elf64_ehdr;

typedef struct {
    uint32_t type, flags;
    uint64_t offset, vaddr, paddr, filesz, memsz, align;
} elf64_phdr;

typedef struct {
    uint64_t magic;
    uint32_t version;
    uint32_t structure_size;
    EFI_MEMORY_DESCRIPTOR *memory_map;
    UINTN memory_map_size;
    UINTN descriptor_size;
    uint32_t descriptor_version;
    uint32_t reserved;
} zhk_boot_info;

static EFI_STATUS read_kernel(EFI_HANDLE image, void **buffer, UINTN *length) {
    EFI_LOADED_IMAGE *loaded = NULL;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *fs = NULL;
    EFI_FILE_HANDLE root = NULL, file = NULL;
    EFI_STATUS status;
    UINTN size = MAX_KERNEL_BYTES;

    status = uefi_call_wrapper(BS->HandleProtocol, 3, image,
                               &LoadedImageProtocol, (void **)&loaded);
    if (EFI_ERROR(status)) return status;
    status = uefi_call_wrapper(BS->HandleProtocol, 3, loaded->DeviceHandle,
                               &FileSystemProtocol, (void **)&fs);
    if (EFI_ERROR(status)) return status;
    status = uefi_call_wrapper(fs->OpenVolume, 2, fs, &root);
    if (EFI_ERROR(status)) return status;
    status = uefi_call_wrapper(root->Open, 5, root, &file,
                               (CHAR16 *)KERNEL_PATH, EFI_FILE_MODE_READ, 0);
    if (EFI_ERROR(status)) {
        uefi_call_wrapper(root->Close, 1, root);
        return status;
    }
    status = uefi_call_wrapper(BS->AllocatePool, 3, EfiLoaderData, size, buffer);
    if (!EFI_ERROR(status)) {
        status = uefi_call_wrapper(file->Read, 3, file, &size, *buffer);
        if (!EFI_ERROR(status)) *length = size;
        else uefi_call_wrapper(BS->FreePool, 1, *buffer);
    }
    uefi_call_wrapper(file->Close, 1, file);
    uefi_call_wrapper(root->Close, 1, root);
    return status;
}

static BOOLEAN valid_elf(const elf64_ehdr *eh, UINTN length) {
    if (length < sizeof(*eh)) return FALSE;
    if (eh->ident[0] != 0x7f || eh->ident[1] != 'E' ||
        eh->ident[2] != 'L' || eh->ident[3] != 'F') return FALSE;
    if (eh->ident[4] != ELFCLASS64 || eh->ident[5] != ELFDATA2LSB ||
        eh->ident[6] != EV_CURRENT) return FALSE;
    if (eh->type != ET_EXEC || eh->machine != EM_X86_64 ||
        eh->version != EV_CURRENT || eh->ehsize != sizeof(*eh) ||
        eh->phentsize != sizeof(elf64_phdr) || eh->phnum == 0) return FALSE;
    if (eh->phoff > length || (UINTN)eh->phnum >
        (length - (UINTN)eh->phoff) / sizeof(elf64_phdr)) return FALSE;
    return TRUE;
}

static EFI_STATUS load_segments(const void *image, UINTN length,
                                const elf64_ehdr *eh) {
    const elf64_phdr *ph = (const elf64_phdr *)((const uint8_t *)image + eh->phoff);
    UINTN i;
    BOOLEAN entry_ok = FALSE;

    for (i = 0; i < eh->phnum; ++i) {
        EFI_PHYSICAL_ADDRESS address;
        UINTN pages;
        uint64_t start, end;
        if (ph[i].type != PT_LOAD || ph[i].memsz == 0) continue;
        if (ph[i].filesz > ph[i].memsz || ph[i].offset > length ||
            ph[i].filesz > length - ph[i].offset) return EFI_LOAD_ERROR;
        if (ph[i].paddr < 0x100000 || ph[i].paddr > 0x40000000ULL ||
            ph[i].memsz > 0x40000000ULL - ph[i].paddr) return EFI_LOAD_ERROR;
        start = ph[i].paddr & ~(PAGE_SIZE - 1);
        end = (ph[i].paddr + ph[i].memsz + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
        if (end <= start) return EFI_LOAD_ERROR;
        pages = (UINTN)((end - start) / PAGE_SIZE);
        address = start;
        if (EFI_ERROR(uefi_call_wrapper(BS->AllocatePages, 4,
                AllocateAddress, EfiLoaderData, pages, &address)))
            return EFI_OUT_OF_RESOURCES;
        SetMem((void *)(UINTN)ph[i].paddr, (UINTN)ph[i].memsz, 0);
        CopyMem((void *)(UINTN)ph[i].paddr,
                (const uint8_t *)image + ph[i].offset, (UINTN)ph[i].filesz);
        if ((ph[i].flags & PF_X) && eh->entry >= ph[i].paddr &&
            eh->entry < ph[i].paddr + ph[i].memsz) entry_ok = TRUE;
    }
    return entry_ok ? EFI_SUCCESS : EFI_LOAD_ERROR;
}

EFI_STATUS EFIAPI efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *system_table) {
    void *kernel = NULL;
    UINTN kernel_size = 0;
    EFI_STATUS status;
    elf64_ehdr *eh;
    zhk_boot_info boot;
    UINTN map_capacity = 128 * 1024;
    UINTN map_key = 0, descriptor_size = 0;
    uint32_t descriptor_version = 0;

    InitializeLib(image, system_table);
    Print(L"ZentBoot 0.1.0 | Zenthra OS Genesis\r\n");
    Print(L"[zentboot] loading \\EFI\\ZENTHRA\\KERNEL.ELF\r\n");
    status = read_kernel(image, &kernel, &kernel_size);
    if (EFI_ERROR(status)) {
        Print(L"[zentboot] kernel file read failed: %r\r\n", status);
        return status;
    }
    eh = (elf64_ehdr *)kernel;
    if (!valid_elf(eh, kernel_size)) {
        Print(L"[zentboot] rejected invalid ELF64 x86_64 image\r\n");
        return EFI_LOAD_ERROR;
    }
    status = load_segments(kernel, kernel_size, eh);
    if (EFI_ERROR(status)) {
        Print(L"[zentboot] kernel segments could not be loaded: %r\r\n", status);
        return status;
    }
    Print(L"[zentboot] kernel loaded; preparing UEFI handoff\r\n");

    status = uefi_call_wrapper(BS->AllocatePool, 3, EfiLoaderData,
                               map_capacity, (void **)&boot.memory_map);
    if (EFI_ERROR(status)) return status;
    boot.magic = ZHK_BOOT_MAGIC;
    boot.version = 1;
    boot.structure_size = sizeof(boot);
    boot.memory_map_size = map_capacity;
    boot.descriptor_size = 0;
    boot.descriptor_version = 0;
    boot.reserved = 0;

    status = uefi_call_wrapper(BS->GetMemoryMap, 5, &boot.memory_map_size,
        boot.memory_map, &map_key, &descriptor_size, &descriptor_version);
    if (EFI_ERROR(status)) {
        Print(L"[zentboot] unable to obtain UEFI memory map: %r\r\n", status);
        return status;
    }
    boot.descriptor_size = descriptor_size;
    boot.descriptor_version = descriptor_version;
    status = uefi_call_wrapper(BS->ExitBootServices, 2, image, map_key);
    if (EFI_ERROR(status)) {
        boot.memory_map_size = map_capacity;
        status = uefi_call_wrapper(BS->GetMemoryMap, 5, &boot.memory_map_size,
            boot.memory_map, &map_key, &descriptor_size, &descriptor_version);
        if (EFI_ERROR(status)) return status;
        boot.descriptor_size = descriptor_size;
        boot.descriptor_version = descriptor_version;
        status = uefi_call_wrapper(BS->ExitBootServices, 2, image, map_key);
        if (EFI_ERROR(status)) return status;
    }

    ((void (*)(zhk_boot_info *))(UINTN)eh->entry)(&boot);
    CpuDeadLoop();
    return EFI_SUCCESS;
}
