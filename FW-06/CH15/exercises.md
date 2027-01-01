# Chapter 15 - Drivers from datasheets (pp. 157-164)

## Concept 15.1 - A correct sw can still be a wrong operation
Field semantics: writing back a 1 to a W1C bit clears a pending event. Sequencing: setting ENABLE before MODE latches the wrong mode in this MODEL.

## Concept 15.2 - OPEN is not zero
Zero is a value with consequences. Assuming reset 0 when the real value is 1 may leave something enabled, clear a field, or make a read-modify-write preserve the wrong bits. An unknown base address treated as 0 writes to whatever lives there.

## Concept 15.3 - Why a generic RMW helper is unsafe
The read returns W1C bits as 1 when pending; writing the word back clears them. Safety depends on each field's access class, not on the C expression.

## Engineering 15.4 - Masks and shifts
See field_check.txt: EN [0], MODE [6:4] = 0x70, DIV [15:8] = 0xFF00. Legal/illegal encodings are tested (mode 6 and div 0 rejected with no bus event) and compared with a host calculation.

## Engineering 15.5 - Init with bounded wait
READY held inactive gives TIMEOUT after 2 writes, state ERROR. FAULT_ORDER (enable first) diverges at k=1. Repair the order; nominal path passes again.

## Independent Engineering Build 15
- API: drv_init, drv_take_event, drv_reset. States UNINIT, CONFIGURING, READY, ERROR. READY only after the completion bit is observed.
- Boundary: completion and expiry together give TIMEOUT; ERROR is sticky until drv_reset (the only MODEL recovery).
- Defect: FAULT_RMW. Configuration looks correct, EVENT is gone; event oracle fails at k=1. Repair: write 0 to the W1C bit.
- Regression: Chapter 13 and 14 tests (regression_ch13.log, regression_ch14.log).
- Quantitative: 2 configuration writes; at most max_polls status reads; recovery work bounded by r attempts * bounded init.
- Not supported: any real register map, reset value or timing. MODEL only.

## Actual results (QEMU virt, MODEL)
| Build | strong oracle | first divergence | weak check |
|---|---|---|---|
| nominal | PASS (7 cases) | - | - |
| FAULT_RMW / c15_init | FAIL | 1 | PASS |
| FAULT_RMW / c15_event | FAIL | - | FAIL |
| FAULT_ORDER / c15_init | FAIL | 1 | FAIL |
| FAULT_ORDER / c15_event | FAIL | - | FAIL |
| FAULT_ORDER / c15_recovery | FAIL | - | FAIL |
