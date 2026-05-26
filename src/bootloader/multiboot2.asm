section .multiboot2
align 8

dd 0xE85250D6              ; magic
dd 0                      ; architecture (i386)
dd mb2_end - mb2_start    ; header length
dd -(0xE85250D6 + 0 + (mb2_end - mb2_start))

mb2_start:

; end tag (REQUIRED)
dw 0
dw 0
dd 8

mb2_end:
