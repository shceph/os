SECTIONS {
    . = 0x1000;
    .text : { *(.text .text.*) }
    .rodata : { *(.rodata) }
    .data : { *(.data) }
    .bss : { *(COMMON) *(.bss) }
    /DISCARD/ : { *(.comment) }
}
