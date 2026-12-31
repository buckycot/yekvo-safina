set architecture riscv:rv32
target remote :1234
break *hang
continue
print result
info registers pc sp ra a0 s1
kill
