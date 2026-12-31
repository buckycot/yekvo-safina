set pagination off
set confirm off
target remote | qemu-system-riscv32 -M virt -bios none -display none -serial null -monitor null -S -gdb stdio -kernel skip_data.elf
restore ram_a5.bin binary 0x80010000
break main
continue
printf "gain=%u\n", (unsigned)(gain)
printf "first=%u\n", (unsigned)(samples[0])
printf "last=%u\n", (unsigned)(samples[15])
printf "seen=%u\n", (unsigned)(helper_seen)
printf "sp=%u\n", (unsigned)($sp)
printf "bss_last=%u\n", (unsigned)(tail)
echo memory dump of RAM\n
x/24wx 0x80010000
kill
quit
