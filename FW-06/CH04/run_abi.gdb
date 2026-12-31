set architecture riscv:rv32
target remote :1234
break *helper_add1
commands
  silent
  printf "BEFORE_CALL\n"
  info registers s1 sp ra
  continue
end
break *hang
commands
  silent
  printf "AFTER_CALL\n"
  info registers s1 sp ra
  print abi_out
  kill
end
continue
