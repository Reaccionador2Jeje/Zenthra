# Zenthra architecture

1. **Firmware** starts ZentBoot through UEFI.
2. **ZentBoot** validates ELF64, loads PT_LOAD segments and exits UEFI Boot Services.
3. **ZHK** receives a versioned boot-information structure and owns the machine after handoff.
4. **HAL** contains architecture-specific CPU/platform operations.
5. **Kernel services** will grow to include memory management, interrupts, scheduling, IPC, drivers and VFS.
6. **Userspace** will host init, services, shell and native applications.

## Hybrid-kernel direction

Essential mechanisms remain privileged while suitable policy and services move into isolated user-space processes as process and IPC foundations mature. This is the architectural direction; Genesis is not yet a complete hybrid kernel.

## Language policy

- C: low-level core and interfaces where ABI simplicity matters.
- Rust: memory-safe services and components as the runtime/toolchain contract matures.
- Assembly: minimal CPU-specific entry and context operations.

Genesis currently contains C and Assembly. Rust is planned, not falsely represented as integrated into the kernel build.

## Portability

Generic kernel code must not assume x86 port I/O, interrupt-controller layout or page-table formats. Those belong behind HAL interfaces. x86_64 is first; AArch64 and RISC-V require independent boot and CPU bring-up.
