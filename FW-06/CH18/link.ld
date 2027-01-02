OUTPUT_ARCH(riscv)
ENTRY(_start)
MEMORY { RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 64K }  /* MODEL: QEMU virt */
SECTIONS {
  .text : { KEEP(*(.text.start)) *(.text*) } > RAM
  .rodata : { *(.rodata* .srodata*) } > RAM
  .data : { *(.data* .sdata*) } > RAM
  .bss (NOLOAD) : ALIGN(4) { __bss_start = .; *(.bss* .sbss* COMMON); . = ALIGN(4); __bss_end = .; } > RAM
  .stack (NOLOAD) : ALIGN(16) { . += 4K; __stack_top = .; } > RAM
}
