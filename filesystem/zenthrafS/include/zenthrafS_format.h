#ifndef ZENTHRAFS_FORMAT_H
#define ZENTHRAFS_FORMAT_H
#include <stdint.h>
#define ZENTHRAFS_MAGIC "ZENTHRA"
#define ZENTHRAFS_BLOCK_SIZE 4096u
#define ZENTHRAFS_FORMAT_MAJOR 0u
#define ZENTHRAFS_FORMAT_MINOR 1u
#define ZENTHRAFS_PRIMARY_SUPERBLOCK_BLOCK 0u
/* Serialized little-endian structure; reserved fields must be zero. */
struct zenthrafs_superblock_v0 {
    uint8_t magic[8];
    uint16_t version_major, version_minor;
    uint32_t block_size;
    uint64_t total_blocks;
    uint64_t metadata_start, metadata_blocks;
    uint64_t allocation_bitmap_start, allocation_bitmap_blocks;
    uint64_t root_object_id;
    uint64_t feature_compat, feature_incompat;
    uint32_t checksum_crc32c;
    uint8_t reserved[4012];
};
_Static_assert(sizeof(struct zenthrafs_superblock_v0) == ZENTHRAFS_BLOCK_SIZE,
               "ZenthraFS superblock must be exactly one block");
#endif
