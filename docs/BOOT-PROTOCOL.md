# ZentBoot → ZHK boot contract, version 1

ZentBoot transfers control to the ELF64 entry point after successful UEFI ExitBootServices.

## Entry state

- CPU mode: x86_64 long mode.
- Interrupts: disabled.
- Direction flag: clear.
- Firmware page tables remain active; Genesis uses identity-mapped physical load addresses.
- The firmware-provided stack is retained for this first milestone.
- Kernel entry uses System V AMD64 calling convention.
- First argument: pointer to `struct zhk_boot_info` in RDI.

## Boot information

Defined in `kernel/zhk/include/boot_info.h`.

| Field | Meaning |
|---|---|
| magic | `ZHK_BOOT_MAGIC` |
| version | Structure version, currently 1 |
| structure_size | Structure size in bytes |
| memory_map | UEFI memory-map buffer |
| memory_map_size | Used bytes in map buffer |
| descriptor_size | Firmware descriptor stride |
| descriptor_version | UEFI descriptor version |

The map buffer remains allocated across ExitBootServices. ZHK must validate all fields and descriptor stride before using it.

Genesis accepts x86_64 ELF64 ET_EXEC images with bounded PT_LOAD segments below 1 GiB. The kernel is linked at 1 MiB. This is an experimental bring-up contract, not a stable public ABI.
