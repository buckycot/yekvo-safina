# CH00 Prediction & Meaning Table

Missing links in the first pin.v starter testbench (later revision adds a MODEL bus store and address decode; see signal_trace.md):
- Software operation: MISSING
- Address decode: MISSING
- Claim boundary: only hardware strobe/flip-flop/wrapper observation is modeled (MODEL).

| Signal | 3 Unproved Claims | Artifact Needed to Prove |
|---|---|---|
| irq | 1) Pending interrupt source 2) Masked/enabled properly 3) Routed to CPU trap | Interrupt controller RTL, CSR/IRQ waveform, trap handler log |
| ready | 1) Downstream accepted data 2) Zero backpressure stalls 3) Timing met on bus | Handshake assertion/waveform, stall counter, STA report |
| tx | 1) Valid UART frame emitted 2) Correct baud timing 3) Connected to board pin | Serializer RTL/tb, oscilloscope/logic capture, XDC pin map |

Why final symptom alone does not show defect ownership:
A stuck-low pin can come from software not writing, wrong address decode, gated clock, flip-flop reset, or wrapper tie-off; only the first divergence in the chain isolates the owner.
