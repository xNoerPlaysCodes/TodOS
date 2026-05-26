ENTRY(_start)

PHDRS {
    text PT_LOAD FLAGS(5); /* R + X */
}

SECTIONS {
    . = 1M;

    /* Multiboot2 header MUST be in load segment */
    .multiboot2 ALIGN(8) : {
        KEEP(*(.multiboot2))
    } :text

    .text : {
        *(.text*)
    } :text

    .rodata : {
        *(.rodata*)
    } :text

    .data : {
        *(.data*)
    } :text

    .bss : {
        *(.bss*)
    } :text

    __kernel_end = .;
}
