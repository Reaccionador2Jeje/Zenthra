#ifndef ZHK_BOOT_INFO_H
#define ZHK_BOOT_INFO_H
#include <stdint.h>
#define ZHK_BOOT_MAGIC UINT64_C(0x5A484B424F4F5431)
#define ZHK_BOOT_INFO_VERSION 1u
struct zhk_boot_info {
    uint64_t magic;
    uint32_t version;
    uint32_t structure_size;
    void *memory_map;
    uint64_t memory_map_size;
    uint64_t descriptor_size;
    uint32_t descriptor_version;
    uint32_t reserved;
};
#endif
