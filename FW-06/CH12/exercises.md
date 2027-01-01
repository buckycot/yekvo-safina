# Chapter 12 - UART (pp. 130-138)

## Concept 1 - State makes access conditional
A TX-data write is legal only when the transmitter can accept a byte. The same store while busy may be lost or overwrite a byte. Invariant: no data write until the readiness predicate has been observed true, and one write per request.

## Concept 2 - Decode a frame
Hypothetical 8N1: 1 start + 8 data + 1 stop, Nbit = 10. At a hypothetical 9600 baud, Tbit = 104.17 us and Tframe = 1.0417 ms. This does not establish EduRV-32 timing: no clock, divider or UART is evidenced.

## Concept 3 - What did the terminal prove?
Only that this observer decoded the expected characters in this run. Still unproven: writes happen only when ready, no bytes are lost under load, timeout behaviour, frame format and baud accuracy, and the register meaning.

## Engineering 1 - Observe the sequence
Ready-after-N cases (1, 3, 5, never) are compared with a predicted event trace (nominal.log). FAULT_PREMATURE still delivers 0x41, but the oracle fails at k=0.

## Engineering 2 - Timing model and observer
See timing.txt. The test-side model transmitter builds the frame from the accepted byte and the host checks it; no waveform was observed. Divider mismatch is about 0.16 %. To promote to RTL/FPGA: evidenced clock, divider relation, framing, pin mapping and a waveform or logic analyzer observation.

## Independent Engineering Build 12
- API: uart_putc_polling(contract, byte, budget). States: VALIDATE, WAIT, SUBMIT, DONE, TIMEOUT. Forbidden: WAIT(not ready) to SUBMIT.
- Reuses mmio.h from Chapter 10. Regression: Chapter 11 tests (regression_ch11.log).
- Quantitative: at most budget status reads and at most 1 data write. A count bound is not a time bound.
- Not supported: EduRV-32 UART address, bits, baud, pins.

## Actual results (QEMU virt, MODEL)
| Build | strong oracle | first divergence | weak check |
|---|---|---|---|
| nominal | PASS (5 cases) | - | - |
| FAULT_PREMATURE / c12_ready1 | FAIL | 0 | PASS |
| FAULT_PREMATURE / c12_ready3 | FAIL | 0 | PASS |
| FAULT_PREMATURE / c12_lastpoll | FAIL | 0 | PASS |
| FAULT_PREMATURE / c12_never | FAIL | 0 | PASS |
