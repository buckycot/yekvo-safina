  .section .text.start, "ax"
  .globl _start
_start:
  la   sp, __stack_top
#ifdef EARLY_HELPER          /* defect: helper runs before .data is valid */
  call read_gain
  mv   s1, a0
#endif
#ifndef SKIP_DATA            /* copy .data from LMA to VMA */
  la   t0, __data_source
  la   t1, __data_start
  la   t2, __data_end
1:bgeu t1, t2, 2f
  lw   t3, 0(t0)
  sw   t3, 0(t1)
  addi t0, t0, 4
  addi t1, t1, 4
  j    1b
2:
#endif
#ifndef SKIP_BSS             /* clear [__bss_start, __bss_end) */
  la   t0, __bss_start
  la   t1, __bss_end
#ifdef SHORT_BSS             /* defect: stops one word early */
  addi t1, t1, -4
#endif
3:bgeu t0, t1, 4f
  sw   zero, 0(t0)
  addi t0, t0, 4
  j    3b
4:
#endif
#ifndef EARLY_HELPER
  call read_gain
  mv   s1, a0
#endif
  la   t0, helper_seen
  sw   s1, 0(t0)
  call main
  .globl hang
hang:
  j    hang
