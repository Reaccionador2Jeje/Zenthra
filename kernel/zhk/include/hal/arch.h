#ifndef ZHK_HAL_ARCH_H
#define ZHK_HAL_ARCH_H
#include <stdint.h>
static inline void zhk_cpu_halt(void) {
    __asm__ volatile ("cli; hlt");
}
static inline void zhk_cpu_pause(void) {
    __asm__ volatile ("pause");
}
static inline void zhk_io_write8(uint16_t port, uint8_t value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
static inline uint8_t zhk_io_read8(uint16_t port) {
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
#endif
