# CH02 Machine-Model Card (RV32I / ILP32)

- Register invariant: x0 reads as zero (ISA rule).
- Load/store rule: arithmetic operates on x0-x31; memory is accessed only via loads/stores.
- Endianness: little-endian. 0xA1B2C3D4 bytes ascending: D4, C3, B2, A1. Does NOT prove bus width, alignment traps, or wait states.
- Encoding check (one.S): add x10, x11, x12 -> rd=10 (a0), rs1=11 (a1), rs2=12 (a2), opcode=0x33 (OP). Verify funct3/funct7 in one_objdump.txt.
- Unknowns for min-of-4 signed ints: ABI register allocation, signedness/overflow policy, memory map.
- Rejected claim: "Byte-order arithmetic proves target memory timing."
