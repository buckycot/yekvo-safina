set pagination off
set confirm off
target remote | qemu-system-riscv32 -M virt -bios none -display none -serial null -monitor null -S -gdb stdio -kernel off_by_one.elf
restore ram_a5.bin binary 0x80010000
break done
continue
printf "ok0=%u\n", (unsigned)(r_ok[0])
printf "calls0=%u\n", (unsigned)(r_calls[0])
printf "ok1=%u\n", (unsigned)(r_ok[1])
printf "calls1=%u\n", (unsigned)(r_calls[1])
printf "ok2=%u\n", (unsigned)(r_ok[2])
printf "calls2=%u\n", (unsigned)(r_calls[2])
printf "ok3=%u\n", (unsigned)(r_ok[3])
printf "calls3=%u\n", (unsigned)(r_calls[3])
echo memory dump of RAM\n
x/24wx 0x80010000
kill
quit
