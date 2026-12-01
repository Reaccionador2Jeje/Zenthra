# Hardware Abstraction Layer

The HAL isolates CPU and platform details from ZHK's architecture-neutral core.

- `x86_64/` — Genesis target; UEFI handoff and serial diagnostics first.
- `aarch64/` — planned ARM64 port.
- `riscv64/` — planned RISC-V 64 port.

Architecture-specific register layouts, assembly and interrupt-controller details belong in the matching port, not in generic kernel code. Planned interfaces include early console, interrupt control, timers, address translation and CPU-local state.

Only the x86_64 Genesis path is being implemented.
