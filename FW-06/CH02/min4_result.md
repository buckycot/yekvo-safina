Actual: -O0 29 instructions, 48-byte frame, leaf (saves x8 only), 3x bge.
-O2 9 instructions, no frame, 3x bge, compare order changed (c/d, then b, then a).
No branchless sequence. Inlining not observable (no caller).
CPI and EduRV-32 clock: OPEN. Static count is not execution time.
Not executed: compile and disassembly only. Evidence: MODEL.
