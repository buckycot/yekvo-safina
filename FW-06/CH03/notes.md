# CH03 Lowering & Fault Notes

- Check order: readelf -h (ELF machine) first, then sections/relocations (objdump -dr).
- Host fault: host.o fails RISC-V target validation (wrong ELF machine).
- Profile fault: rv32im can emit mul; rv32i falls back to software/libgcc helper (__mulsi3) if multiply is needed.
- Static size != dynamic count != wall time (loops, branches, CPI, f_clk).
