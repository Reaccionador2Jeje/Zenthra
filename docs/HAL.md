# Hardware Abstraction Layer

ZHK keeps CPU and platform-specific operations behind the HAL boundary.

Genesis provides a minimal x86_64 interface for CPU halt/pause and 8-bit port
I/O. These primitives are privileged and kernel-only. Drivers and generic
kernel services should depend on HAL interfaces rather than embedding
architecture instructions.

Future architecture backends must implement equivalent interfaces without
assuming x86 port I/O, GDT/IDT layout, or x86 page-table formats.
