#ifndef ZHK_MEMORY_H
#define ZHK_MEMORY_H
#include <stdbool.h>
#include <stdint.h>
#define ZHK_PAGE_SIZE 4096ULL
#define ZHK_PMM_LIMIT (4ULL * 1024ULL * 1024ULL * 1024ULL)
#define ZHK_PMM_MAX_PAGES (ZHK_PMM_LIMIT / ZHK_PAGE_SIZE)
bool zhk_pmm_init(const void *memory_map, uint64_t memory_map_size,
                 uint64_t descriptor_size);
uint64_t zhk_pmm_alloc_page(void);
bool zhk_pmm_free_page(uint64_t physical_address);
uint64_t zhk_pmm_free_pages(void);
#endif
