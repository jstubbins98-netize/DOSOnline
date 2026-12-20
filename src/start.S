.code16gcc
.section .start,"ax"
.global _start
_start:
    cld
    pushw %cs
    popw %ds
    pushw %cs
    popw %es
    movl $0xfffc,%esp
    movw $__bss,%di
    movw $__end,%cx
    subw %di,%cx
    xorw %ax,%ax
    rep stosb
    call main
    movw $0x4c00,%ax
    int $0x21
