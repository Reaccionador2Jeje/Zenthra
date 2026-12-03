# ZHK physical memory manager — Core milestone

The first physical page-frame allocator consumes the UEFI memory map passed by
ZentBoot. It treats only UEFI Conventional Memory (type 7) as available and
keeps all other memory types reserved.

## Current constraints

- 4 KiB page frames.
- Physical-address window: first 4 GiB.
- First 1 MiB is reserved.
- A static bitmap tracks frames; allocation is a linear first-fit scan.
- The allocator is single-core and is not yet synchronized.
- Returned addresses rely on the identity mapping inherited from UEFI.
- No virtual-memory manager, heap, reclaim, NUMA, or SMP support yet.

The allocator must not be used until the boot map has been validated. Future
work will replace the inherited mapping assumption with an explicit direct map,
add locking/atomic operations, and introduce a virtual-memory subsystem.
