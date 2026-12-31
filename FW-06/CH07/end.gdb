set pagination off
set confirm off
target remote | qemu-system-riscv32 -M virt -bios none -display none -serial null -monitor null -S -gdb stdio -kernel app.elf
restore ram_a5.bin binary 0x80010000
break hang
continue
printf "result=%u\n", (unsigned)(result)
echo memory dump of RAM\n
x/24wx 0x80010000
kill
quit
