    .section .text.start
    .globl _start
_start:
    la   sp, stack_top
    call main
hang:
    j    hang
    .section .bss
    .align 4
    .space 1024
stack_top:
