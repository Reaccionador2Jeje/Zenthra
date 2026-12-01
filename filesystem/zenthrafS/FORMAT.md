# ZenthraFS — format draft 0

ZenthraFS is the planned native filesystem. This is a development specification, not a production-ready filesystem.

## Compatibility

- The UEFI System Partition remains FAT32 so standard firmware can locate ZentBoot.
- The native data partition will use ZenthraFS.
- Kernel access will be mediated by VFS.
- FAT32 is initially intended for boot-media interoperability.

## Draft geometry

All integers are little-endian. Logical block size: 4096 bytes.

| Region | Purpose |
|---|---|
| Block 0 | Primary superblock |
| Blocks 1–7 | Reserved |
| Block 8 onward | Allocation bitmap, metadata and data extents |

The superblock contains an eight-byte magic, format version, block size, total block count, metadata locations, feature flags and CRC32C checksum.

## Safety requirements

1. Mount read-only until geometry, bounds and checksums are validated.
2. Reject unknown incompatible feature flags.
3. Check all ranges for overflow and device bounds before I/O.
4. Do not replay a journal until transaction recovery is tested.
5. Never format a device implicitly during boot.

The writer, allocator, journal and VFS driver are future milestones.
