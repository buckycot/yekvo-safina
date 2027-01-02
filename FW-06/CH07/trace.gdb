set pagination off
set confirm off
target remote | qemu-system-riscv32 -M virt -bios none -display none -serial null -monitor null -S -gdb stdio -kernel app.elf
restore ram_a5.bin binary 0x80010000
break _start
continue
while $pc != (unsigned)&main
  x/i $pc
  stepi
end
x/i $pc
kill
quit
