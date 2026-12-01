# Roadmap

## 0.1.0 Genesis — current
- [x] Repository architecture and boot contract.
- [x] UEFI bootloader foundation and ELF64 loading path.
- [x] Freestanding kernel entry and serial diagnostics.
- [x] Initial ZenthraFS format draft.
- [ ] CI build verified on hosted runner.
- [ ] QEMU/OVMF boot verified in CI.

## 0.2.0 Core
- Physical memory map normalization and page-frame allocator.
- Architecture HAL interfaces.
- GDT/IDT and exception reporting.
- Kernel panic diagnostics.

## 0.3.0 Storage
- Block-device interface and VFS contracts.
- ZenthraFS parser and read-only mount.
- FAT32 read-only boot-media access.

## 0.4.0 Runtime
- Kernel/user privilege boundary.
- Process and thread model, scheduler and IPC.
- Init process and basic shell.

## 0.5.0 Hardware
- PCI/PCIe enumeration, timers and interrupt controllers.
- Storage and input drivers.
- AArch64 and RISC-V bring-up.

## 0.6.0 Graphics
- Framebuffer console, display abstraction, compositor and window system.

## 1.0.0 Evolution
A stable release requires a documented ABI, robust memory isolation, filesystem recovery tests, driver model, update strategy, security review and repeatable hardware coverage. No release date is promised before these gates are met.
