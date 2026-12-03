#include "memory.h"
#include <stddef.h>
#include <stdint.h>

/* UEFI descriptor fields used here: Type, PhysicalStart, NumberOfPages. */
#define UEFI_CONVENTIONAL_MEMORY 7u
#define ZHK_PMM_RESERVED_LOW_PAGES 256u
#define ZHK_BITMAP_BYTES (ZHK_PMM_MAX_PAGES / 8ULL)

static uint8_t frame_bitmap[ZHK_BITMAP_BYTES];
static uint8_t allocated_bitmap[ZHK_BITMAP_BYTES];
static uint64_t free_page_count;

static uint32_t read_u32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static uint64_t read_u64(const uint8_t *p) {
    return (uint64_t)read_u32(p) | ((uint64_t)read_u32(p + 4) << 32);
}
static bool page_is_used(uint64_t page) {
    return (frame_bitmap[page >> 3] & (uint8_t)(1u << (page & 7u))) != 0;
}
static void set_page_used(uint64_t page, bool used) {
    uint8_t mask = (uint8_t)(1u << (page & 7u));
    if (used) frame_bitmap[page >> 3] |= mask;
    else frame_bitmap[page >> 3] &= (uint8_t)~mask;
}
static bool page_was_allocated(uint64_t page) {
    return (allocated_bitmap[page >> 3] & (uint8_t)(1u << (page & 7u))) != 0;
}
static void set_page_allocated(uint64_t page, bool allocated) {
    uint8_t mask = (uint8_t)(1u << (page & 7u));
    if (allocated) allocated_bitmap[page >> 3] |= mask;
    else allocated_bitmap[page >> 3] &= (uint8_t)~mask;
}

bool zhk_pmm_init(const void *memory_map, uint64_t memory_map_size,
                  uint64_t descriptor_size) {
    const uint8_t *map = (const uint8_t *)memory_map;
    uint64_t offset, i;
    if (!map || descriptor_size < 40 || memory_map_size == 0 ||
        memory_map_size % descriptor_size != 0) return false;

    for (i = 0; i < ZHK_BITMAP_BYTES; ++i) {
        frame_bitmap[i] = 0xffu;
        allocated_bitmap[i] = 0;
    }
    free_page_count = 0;

    for (offset = 0; offset < memory_map_size; offset += descriptor_size) {
        const uint8_t *d = map + offset;
        uint32_t type = read_u32(d);
        uint64_t start, pages, end, first_page, last_page, page;
        if (type != UEFI_CONVENTIONAL_MEMORY) continue;

        start = read_u64(d + 8);
        pages = read_u64(d + 24);
        if (pages == 0 || start >= ZHK_PMM_LIMIT) continue;
        if (pages > (UINT64_MAX - start) / ZHK_PAGE_SIZE) continue;
        end = start + pages * ZHK_PAGE_SIZE;
        if (end > ZHK_PMM_LIMIT) end = ZHK_PMM_LIMIT;

        first_page = (start + ZHK_PAGE_SIZE - 1) / ZHK_PAGE_SIZE;
        last_page = end / ZHK_PAGE_SIZE;
        if (first_page < ZHK_PMM_RESERVED_LOW_PAGES)
            first_page = ZHK_PMM_RESERVED_LOW_PAGES;
        if (last_page > ZHK_PMM_MAX_PAGES) last_page = ZHK_PMM_MAX_PAGES;
        for (page = first_page; page < last_page; ++page) {
            if (page_is_used(page)) {
                set_page_used(page, false);
                ++free_page_count;
            }
        }
    }
    return free_page_count != 0;
}

uint64_t zhk_pmm_alloc_page(void) {
    uint64_t page;
    if (free_page_count == 0) return 0;
    for (page = ZHK_PMM_RESERVED_LOW_PAGES;
         page < ZHK_PMM_MAX_PAGES; ++page) {
        if (!page_is_used(page)) {
            set_page_used(page, true);
            set_page_allocated(page, true);
            --free_page_count;
            return page * ZHK_PAGE_SIZE;
        }
    }
    return 0;
}

bool zhk_pmm_free_page(uint64_t physical_address) {
    uint64_t page;
    if ((physical_address & (ZHK_PAGE_SIZE - 1)) != 0 ||
        physical_address >= ZHK_PMM_LIMIT) return false;
    page = physical_address / ZHK_PAGE_SIZE;
    if (page < ZHK_PMM_RESERVED_LOW_PAGES || !page_is_used(page) ||
        !page_was_allocated(page)) return false;
    set_page_allocated(page, false);
    set_page_used(page, false);
    ++free_page_count;
    return true;
}

uint64_t zhk_pmm_free_pages(void) {
    return free_page_count;
}
