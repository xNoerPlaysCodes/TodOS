; -------------------------------------------------------------------
; Multiboot-compatible kernel entry point
; -------------------------------------------------------------------

global _start
extern kload_main

; -------------------------------------------------------------------
; Multiboot Header (required for GRUB)
; -------------------------------------------------------------------
section .multiboot
align 4
    dd 0x1BADB002          ; magic number
    dd 0x03                ; flags: align modules on page boundaries
    dd -(0x1BADB002 + 0x03) ; checksum

; -------------------------------------------------------------------
; Code Section
; -------------------------------------------------------------------
section .text
bits 32

_start:
    ; ---------------------------------------------------------------
    ; 1. Set up stack
    ; ---------------------------------------------------------------
    mov esp, stack_top

    ; Ensure 16-byte alignment (required by some ABIs)
    ; The stack grows downward, so we align ESP down
    and esp, 0xfffffff0

    ; ---------------------------------------------------------------
    ; 2. Save Multiboot parameters
    ;    Note: We push after alignment, but we need to maintain
    ;    alignment. Since we push 2 values (8 bytes), we need to
    ;    adjust ESP by 8 bytes first to keep it 16-byte aligned
    ;    after the pushes.
    ; ---------------------------------------------------------------
    sub esp, 8              ; Reserve space to keep 16-byte alignment
    
    push ebx                ; multiboot info pointer (argument 2)
    push eax                ; magic value (argument 1)

    ; At this point, ESP is 16-byte aligned because:
    ;   Original ESP was aligned to 16 bytes
    ;   - sub esp, 8   -> ESP is now 8 mod 16
    ;   - push ebx     -> ESP becomes 4 mod 16
    ;   - push eax     -> ESP becomes 0 mod 16  (correct alignment)
    
    ; ---------------------------------------------------------------
    ; 3. Call the main kernel function
    ;    void kload_main(int magic, void* multiboot_info)
    ; ---------------------------------------------------------------
    call kload_main

    ; ---------------------------------------------------------------
    ; 4. Halt if we ever return (should not happen)
    ; ---------------------------------------------------------------
.hang:
    cli                     ; disable interrupts
    hlt                     ; halt CPU
    jmp .hang               ; infinite loop

; -------------------------------------------------------------------
; BSS Section (uninitialized data)
; -------------------------------------------------------------------
section .bss
align 16

stack_bottom:
    resb 16384              ; 16 KB stack
stack_top:
