/* MODEL memory map inside QEMU virt RAM. NOT EduRV-32 addresses. */
ENTRY(_start)
STACK_SIZE = DEFINED(STACK_SIZE) ? STACK_SIZE : 1024;
MEMORY {
  ROM (rx)  : ORIGIN = 0x80000000, LENGTH = 16K
  RAM (rwx) : ORIGIN = 0x80010000, LENGTH = 8K
}
SECTIONS {
  .text : { KEEP(*(.text.start)) *(.text*) *(.rodata*) . = ALIGN(4); } > ROM
  .data : { . = ALIGN(4); __data_start = .; *(.data*) . = ALIGN(4); __data_end = .; } > RAM AT> ROM
  __data_source = LOADADDR(.data);
  .bss (NOLOAD) : { . = ALIGN(4); __bss_start = .; *(.bss*) *(COMMON) *(.sbss.tail) . = ALIGN(4); __bss_end = .; } > RAM
  __stack_top = ORIGIN(RAM) + LENGTH(RAM);
  __stack_bottom = __stack_top - STACK_SIZE;
  ASSERT(__bss_end <= __stack_bottom, "static data overlaps the stack reservation")
}
