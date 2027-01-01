# Chapter 14 - Interrupts (pp. 148-156)

## Concept 1 - "The ISR executed" is not enough
Still unproven: that the right source became eligible and the cause was identified, that the event was completed (no immediate re-entry), that interrupted state was preserved and the foreground continued correctly.

## Concept 2 - Interrupt, exception, trap
Interrupt: asynchronous to the instruction stream. Exception: an unusual condition caused by an instruction. Trap: the control transfer caused by either. A CSR in the architecture manual shows what may exist; only the local core description, RTL or a directed observation shows what a given EduRV-32 revision implements.

## Concept 3 - volatile is not interrupt safety
volatile keeps the accesses, but count++ is still load, add, store. An event between load and store loses an update (c14_shared: result 1 instead of 2). Invariant "total = number of increments" needs single-writer variables or another evidenced mechanism.

## Engineering 1 - Event source and joint observer
Nominal trace matches the prediction. With FAULT_NO_COMPLETE the first divergence is row 3 (source not returned to quiescence); repeated entry is the downstream effect. Repaired, and Chapter 13 tests rerun (regression_ch13.log).

## Engineering 2 - Latency
Intervals: event to entry, and event to completion. 12 MODEL observations in latency.txt: 0..6 and 3..9 ticks. The schedule (opportunity every 7 ticks) and the 3-tick service time are model assumptions. Not WCET and not physical time.

## Independent Engineering Build 14
- Foreground: sum of 0..99 with an event at i = 37; sum = 4950, one entry, one completion.
- Shared-state choice: single writer per variable. Completion: source cleared inside service.
- Quantitative: latency <= 6 ticks when opportunities come every 7 ticks; utilization U = rate * service time (for example 10 events/s * 1 ms = 0.01, assumed values).
- Not supported: this is a software model of dispatch. Trap entry, context save/restore, CSRs and return instruction are NOT tested.

## Actual results (QEMU virt, MODEL)
| Build | strong oracle | first divergence | weak check |
|---|---|---|---|
| nominal | PASS (3 cases) | - | - |
| FAULT_NO_COMPLETE / c14_lifecycle | FAIL | 3 | PASS |
| FAULT_NO_COMPLETE / c14_foreground | FAIL | - | PASS |
