# Zenthra OS

**Beyond the conventional.** An independent operating system built from the ground up.

Zenthra is not a Linux distribution or a desktop layer over another kernel. Its native foundations are **ZentBoot**, **ZHK (Zenthra Hybrid Kernel)** and **ZenthraFS**.

## Genesis status

The first bring-up target is x86_64 UEFI under QEMU. Genesis aims to boot a freestanding ELF64 kernel, pass a versioned boot-information structure and print kernel diagnostics over the serial console. AArch64 and RISC-V are planned ports, not yet supported boot targets.

## Layers

```text
UEFI firmware -> ZentBoot -> ZHK -> HAL / kernel services -> future userspace
```

## Build (Debian / Ubuntu)

```sh
sudo apt update
sudo apt install build-essential binutils gnu-efi qemu-system-x86 ovmf dosfstools mtools
make all
make image
make run
```

See [Development](docs/DEVELOPMENT.md), [Architecture](docs/ARCHITECTURE.md), [Boot contract](docs/BOOT-PROTOCOL.md) and [Roadmap](docs/ROADMAP.md).

## Repository map

- `boot/zentboot/` — native UEFI loader and ELF64 loader.
- `kernel/zhk/` — freestanding kernel, entry point and boot contract.
- `hal/` — architecture-specific boundaries.
- `filesystem/zenthrafS/` — native filesystem format draft.
- `userspace/`, `runtime/`, `libraries/`, `graphics/` — future OS layers.
- `.github/workflows/` — build and source validation.

## Principles

1. Develop the kernel, boot path, ABI and native filesystem in this repository.
2. Keep CPU-specific code behind HAL boundaries.
3. Use C for low-level interfaces, Rust for suitable memory-safe components and minimal Assembly for CPU entry operations.
4. Version boot contracts and document ownership/lifetimes.
5. Mark incomplete features honestly; Genesis is not production-ready.

## Targets

| Architecture | Status |
|---|---|
| x86_64 UEFI | Genesis bring-up target |
| AArch64 | Planned |
| RISC-V 64 | Planned |

Licensed under Apache-2.0.
