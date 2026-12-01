#include "boot_info.h"
#include <stddef.h>
#include <stdint.h>
static inline void outb(uint16_t port, uint8_t value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
static inline uint8_t inb(uint16_t port) {
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
static void serial_init(void) {
    outb(0x3f9, 0x00); outb(0x3fb, 0x80);
    outb(0x3f8, 0x03); outb(0x3f9, 0x00);
    outb(0x3fb, 0x03); outb(0x3fa, 0xc7); outb(0x3fc, 0x0b);
}
static void serial_putc(char c) {
    unsigned timeout = 100000;
    while (!(inb(0x3fd) & 0x20) && --timeout) { }
    outb(0x3f8, (uint8_t)c);
}
static void serial_write(const char *s) {
    while (*s) { if (*s == '\n') serial_putc('\r'); serial_putc(*s++); }
}
static void halt_forever(void) { for (;;) __asm__ volatile ("hlt"); }
void zhk_entry(const struct zhk_boot_info *boot) {
    serial_init();
    serial_write("\nZHK: Zenthra Hybrid Kernel 0.1.0-genesis\n");
    serial_write("ZHK: entered through ZentBoot\n");
    if (!boot || boot->magic != ZHK_BOOT_MAGIC ||
        boot->version != ZHK_BOOT_INFO_VERSION ||
        boot->structure_size < sizeof(*boot)) {
        serial_write("ZHK: FATAL: invalid boot information\n");
        halt_forever();
    }
    serial_write("ZHK: boot contract validated\n");
    serial_write("ZHK: UEFI memory map received\n");
    serial_write("ZHK: Genesis bring-up complete\n");
    halt_forever();
}
