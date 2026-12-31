.text
.globl helper_add1
helper_add1:
    addi sp, sp, -16
    sw   s1, 0(sp)
    li   s1, 0xdead
    addi a0, a0, 1
    lw   s1, 0(sp)
    addi sp, sp, 16
    ret
