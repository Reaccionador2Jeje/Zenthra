#include "boot_info.h"
#include "memory.h"
#include "hal/arch.h"
#include <stddef.h>
#include <stdint.h>

static void serial_init(void) {
    zhk_io_write8(0x3f9, 0x00); zhk_io_write8(0x3fb, 0x80);
    zhk_io_write8(0x3f8, 0x03); zhk_io_write8(0x3f9, 0x00);
    zhk_io_write8(0x3fb, 0x03); zhk_io_write8(0x3fa, 0xc7);
    zhk_io_write8(0x3fc, 0x0b);
}
static void serial_putc(char c) {
    unsigned timeout = 100000;
    while (!(zhk_io_read8(0x3fd) & 0x20) && --timeout) zhk_cpu_pause();
    zhk_io_write8(0x3f8, (uint8_t)c);
}
static void serial_write(const char *s) {
    while (*s) { if (*s == '\n') serial_putc('\r'); serial_putc(*s++); }
}
static void halt_forever(void) {
    for (;;) zhk_cpu_halt();
}

void zhk_entry(const struct zhk_boot_info *boot) {
    uint64_t probe;
    serial_init();
    serial_write("\nZHK: Zenthra Hybrid Kernel 0.2.0-core\n");
    serial_write("ZHK: entered through ZentBoot\n");
    if (!boot || boot->magic != ZHK_BOOT_MAGIC ||
        boot->version != ZHK_BOOT_INFO_VERSION ||
        boot->structure_size < sizeof(*boot) ||
        !boot->memory_map || boot->descriptor_size < 40 ||
        boot->memory_map_size == 0) {
        serial_write("ZHK: FATAL: invalid boot information\n");
        halt_forever();
    }
    serial_write("ZHK: boot contract validated\n");
    if (!zhk_pmm_init(boot->memory_map, boot->memory_map_size,
                      boot->descriptor_size)) {
        serial_write("ZHK: FATAL: physical memory map rejected\n");
        halt_forever();
    }
    serial_write("ZHK: physical memory manager online\n");
    probe = zhk_pmm_alloc_page();
    if (probe == 0 || !zhk_pmm_free_page(probe)) {
        serial_write("ZHK: FATAL: page-frame allocator self-test failed\n");
        halt_forever();
    }
    serial_write("ZHK: page-frame allocate/free self-test passed\n");
    serial_write("ZHK: Core 0.2 foundation initialized\n");
    halt_forever();
}
