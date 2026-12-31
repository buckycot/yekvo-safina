# Chapter 3 Exercises: From Source Code to Instructions

### Concept 1: One fact from each layer (`triple`)
* **Source:** returns `x + x + x`.
* **ELF header:** `ELF32`, little-endian, `Machine: RISC-V`.
* **Disassembly:** shift-and-add lowering without `mul`.
* **Needs execution:** `result == 42` (observed in QEMU `MODEL`, not EduRV-32 silicon).

### Concept 2: Checks before claiming an object is for EduRV-32
1. ELF header (`Class`, `Data`, `Machine` via `readelf -h`).
2. Emitted instructions stay inside RV32I (no `mul`).
3. Relocations and helper symbols (e.g., `__mulsi3`) resolve cleanly.
4. Flags/ABI match (`-march=rv32i -mabi=ilp32 -ffreestanding`).

### Concept 3: Code size is not time
* Static size (`N_static`, `S_inst = 4 * N_static`) does not equal dynamic count (`N_dyn`) or wall time (`T_CPU = N_dyn * CPI / f_clk`). `f()` at `-O2` is 8 static instructions (hand-estimated ~20 for 4 iterations); CPI and `f_clk` remain `OPEN`.

### Engineering 1: `f()` at two optimisation levels
* **`-O0` (27 static in notes):** `00-08` prologue (48 B frame), `0c-10` store `a`/`b`, `14-1c` init `acc`/`i` + jump, `20-3c` `acc += (a+i)^b`, `40-48` `i++`, `4c-54` loop test, `58-68` return/epilogue.
* **`-O2` (8 static in notes):** `00-08` copy `a`, `end = a+4`, `acc = 0`; `0c-18` XOR/inc/add/branch; `1c` return (counter `i` and frame removed; behavior unchanged).

### Engineering 2: Translation errors & profile checks
* **Host fault:** `host.o` produced `ELF64` / `X86-64` (`host_readelf.txt`); repaired with RISC-V cross-compiler (`readelf_h.txt`, `readelf_S.txt`).
* **Profile lowering:** `mul_rv32im` can emit `mul`; `mul_rv32i` falls back to `__mulsi3` (`MODEL`).

### Challenge: Minimum of four
* Cross-references `challenge.md`, `../CH02/min4_prediction.txt`, `min4_O0.dump`, `min4_O2.dump`, and `min4_result.md` (build and disassembly only, `MODEL`).

## Additions

### Concept 2: why the ELF header is checked first
If class, machine or endianness is wrong, the disassembly and link results describe the wrong target, so later checks are meaningless.

### Concept 3: loop example
A loop body of 4 instructions run 10,000 times executes about 40,000 instructions, although only 4 are stored. Time also depends on CPI and clock frequency.
