# Chapter 11 - MMIO in practice (pp. 121-129)

## Concept 1 - Model claim or hardware claim?
| Statement | Evidence needed |
|---|---|
| C uses a volatile 32-bit access | source |
| compiler emitted a word store | disassembly of the build |
| model observed exactly one write | model run with an event observer |
| FPGA register accepted the write | RTL/FPGA observation with a controlled address and register contract |
Each step adds an observation the earlier one does not contain: source is not machine code, machine code is not execution, a model is not the hardware.

## Concept 2 - A weak oracle
Writing V twice then reading V passes a final-value test, but a requirement of exactly one write (Nw = 1) is violated. Minimum extra observation: a write-event counter (or ordered event log) independent of the component.

## Engineering 1 - Extend the case
Added a read-only ID and a write-only CTRL register. The same component is reused; the binding carries the access class and rejects the illegal direction without touching the bus (c11_readonly, c11_writeonly in nominal.log).

## Engineering 2 - Adversarial fault
FAULT_NEIGHBOR reads DEMO+4, which holds the same value V. Predicted first divergence: target identity of the READ. The value check passes; the event oracle fails at k=1. Repair: restore the binding. FAULT_DUP is also caught at k=1.

## Independent Engineering Build 11
- New MODEL contract: THRESH, RW, 32-bit, legal 0..1023. I wrote this contract myself because no external one was supplied, so transfer to a register I did not design stays OPEN.
- Binding: same reg_t, max = 1023. Oracle: event vector from the test. Fault: FAULT_RANGE (1024 reaches the register).
- Regression: Chapter 10 tests rerun (regression_ch10.log).
- Quantitative: writes per accepted call = 1, per rejected call = 0. Not valid for side-effect or retrying drivers.

## Actual results (QEMU virt, MODEL)
| Build | strong oracle | first divergence | weak check |
|---|---|---|---|
| nominal | PASS (4 cases) | - | - |
| FAULT_NEIGHBOR / c11_demo | FAIL | 1 | PASS |
| FAULT_DUP / c11_demo | FAIL | 1 | PASS |
| FAULT_DUP / c11_writeonly | FAIL | 1 | PASS |
| FAULT_DUP / c11_transfer | FAIL | 1 | PASS |
| FAULT_RANGE / c11_transfer | FAIL | 1 | PASS |
