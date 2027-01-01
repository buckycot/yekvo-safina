# Chapter 10 - Memory-mapped I/O (pp. 111-120)

## Concept 1 - What does volatile prove?
Compiler-visible: the access through the volatile lvalue is performed as written by the program (not removed or merged with another volatile access). It does not prove that the address belongs to a device, that the width is legal, that the access is atomic, that it is ordered against other hardware agents, or that the device accepted it. Those come from the hardware/software contract and an observer.

## Concept 2 - Width is meaning
Four byte stores are four transactions, each with width 8. A contract that permits only 32-bit access may reject them, ignore them, or act on each one separately (side effects four times, or a partially updated value visible in between). Equal final bytes in a software model say nothing about transaction width or count.

## Concept 3 - Evidence boundary
Strongest claim: the source uses a volatile 32-bit store, the compiled artifact contains an RV32I sw, and the model observed the expected transaction. For FPGA behaviour we still need the controlled address map and register semantics, then an observation on RTL or the board (bus request, decode, register value, or external effect).

## Engineering 1 - One read and one write
Component boundary: mc_read_status() and mc_send() own the access rules; addresses are passed in a binding struct (mc.h), so platform facts stay outside. Disassembly (component_disasm.txt) shows lw for the read and sw for the write. Observation (nominal.log): one R32 and one W32, matching the prediction.

## Engineering 2 - A better oracle
The oracle records every transaction (kind, width, address, data) and compares it with a vector written by the test, not produced by the component. With FAULT_DUP the final register value is unchanged, so readback passes, but the event list has a second write (fault_dup.log). Limit: the hook sees only accesses made through mmio.h.

## Independent Engineering Build 10
- Requirement: send one 32-bit command with exactly one write; read status once on request; reject misaligned bindings with no access.
- Integration seam: uses the Day 2 startup pattern (stack and .bss before main); later chapters include this mmio.h.
- Fault: FAULT_WIDTH (sb instead of sw). Weak readback passes, event oracle fails at k=0. Repair: 32-bit write; repaired.log equals nominal.log.
- Quantitative: accepted address A mod 4 = 0; N_write = 1 per send. Stops applying if retries or read-modify-write are added.
- Not supported: any EduRV-32 address, register meaning, FPGA behaviour, timing. MODEL only.

## Actual results (QEMU virt, MODEL)
| Build | strong oracle | first divergence | weak check |
|---|---|---|---|
| nominal | PASS (3 cases) | - | - |
| FAULT_WIDTH / c10_write | FAIL | 0 | PASS |
| FAULT_DUP / c10_write | FAIL | 1 | PASS |
