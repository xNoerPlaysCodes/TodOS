global _start
extern kload_main

section .text
bits 32

_start:
    mov esp, stack_top

    push ebx        ; multiboot info pointer
    push eax        ; magic value

    call kload_main

.hang:
    cli
    hlt
    jmp .hang

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:
