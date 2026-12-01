.section .text
.global _start
.type _start, @function
.extern zhk_entry
_start:
    cli
    cld
    call zhk_entry
1:
    hlt
    jmp 1b
.size _start, . - _start
.section .note.GNU-stack,"",@progbits
