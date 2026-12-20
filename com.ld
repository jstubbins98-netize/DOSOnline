OUTPUT_FORMAT(binary)
ENTRY(_start)
SECTIONS {
 . = 0x100;
 .text : { *(.start) *(.text*) *(.rodata*) }
 .data : { *(.data*) }
 __bss = .;
 .bss : { *(.bss*) *(COMMON) }
 __end = .;
 ASSERT(__end < 0xc000, "Not enough stack space")
 /DISCARD/ : { *(.eh_frame*) *(.note*) *(.comment*) }
}
