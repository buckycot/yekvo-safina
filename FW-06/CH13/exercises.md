# Chapter 13 - Timer and timebase (pp. 139-147)

## Concept 1 - Ticks, time and authority
With only width and progression known: 500 ticks elapsed (if the interval is shorter than one wrap). Milliseconds need an evidenced tick frequency (and its error).

## Concept 2 - Boundary ownership
Rule chosen: if READY and expiry are seen in the same observation, TIMEOUT wins and nothing is submitted (the byte must be submitted before the deadline). If unspecified, the result depends on the order of the two checks, although UART and timer are each correct.

## Concept 3 - Wrap-safe reasoning
MODEL-16: 1000 to 1100 = 100 ticks; 65486 to 50 = (50 - 65486) mod 65536 = 100 ticks. Valid only while the true interval is less than 65536 ticks.

## Engineering 1 - Joint observer
One event list holds counter samples, READY observations and the transmit write. Cases: immediate, before timeout, never, boundary, rollover. FAULT_SUBMIT_FIRST passes the timer vectors but fails the joint oracle at k=1.

## Engineering 2 - Coherent multiword read
MODEL: 64-bit counter at 0x00000000FFFFFFFF that advances after every word read. Low-then-high gives 0x00000001FFFFFFFF, which the counter never held (fault_tear.log). Repair: high-low-high with retry, derived from this MODEL only.

## Independent Engineering Build 13
- Requirement: submit one byte before 30 ticks elapse, otherwise TIMEOUT with zero submits.
- Ownership: UART owns readiness and transmit; timebase owns ticks; policy owns the next action.
- Regression: Chapter 12 tests (regression_ch12.log).
- Quantitative: modular bound interval < 2^32 ticks; polls <= max_polls (guards a stopped counter). Work per poll = 2 reads.
- Not supported: any tick frequency, timer address or microseconds.

## Actual results (QEMU virt, MODEL)
| Build | strong oracle | first divergence | weak check |
|---|---|---|---|
| nominal | PASS (8 cases) | - | - |
| FAULT_SUBMIT_FIRST / c13_immediate | FAIL | 1 | PASS |
| FAULT_SUBMIT_FIRST / c13_before | FAIL | 1 | PASS |
| FAULT_SUBMIT_FIRST / c13_never | FAIL | 1 | PASS |
| FAULT_SUBMIT_FIRST / c13_boundary | FAIL | 1 | PASS |
| FAULT_SUBMIT_FIRST / c13_rollover_ok | FAIL | 1 | PASS |
| FAULT_SUBMIT_FIRST / c13_rollover_to | FAIL | 1 | PASS |
| FAULT_TEAR / c13_coherent | FAIL | 1 | PASS |
