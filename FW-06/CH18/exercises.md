# Chapter 18: concurrency before an RTOS

## Concept 1: Boolean flag
A flag can say "the condition is true now". Five arrivals before the consumer clears it leave the same value as one arrival, so the count is lost.

## Concept 2: U < 1 is not proof
U is an average. It ignores release phasing, long non-preemptible steps, blocking, interrupts, jitter and deadlines shorter than periods.

## Concept 3: four different properties
Visibility: the other context can observe the new value (volatile only constrains the compiler). Atomicity: an update cannot be split. Ownership: one writer has authority over the state. Event conservation: every produced event is consumed, queued or counted as dropped.

## Engineering A: blocking operation to timed state machine
tel_step: IDLE -> WAITING -> completion or timeout (40 units) -> IDLE. Missing event ends in a counted timeout. FAULT_NO_TIMEOUT removes that transition (fault_no_timeout.log). Repair and rerun.

## Engineering B: bounded queue
Capacity 4, policy reject newest and count it. Producer faster than consumer:
Np=40, Nc=11, Nq=3, Nd=26, high-water mark=4. The identity Np = Nc + Nq + Nd holds.

## Independent Engineering Build 18
- Three activities: acquisition (periodic, every 10 units), telemetry (queue driven, waits on a modelled device), diagnostics (released by events at 25 and 73).
- Invariants: acquisition response <= 10; conservation; no unbounded wait.
- Nominal: Rmax observed = 1 units, drops 0. Slow device (delay 120, longer than the 40 unit timeout): Rmax = 1, 7 timeouts, drops 26 counted.
- Defect: FAULT_BLOCKING (each step is still logically right, system misses deadlines). First late acquisition: index 1.
- Also: FAULT_BOOL_FLAG breaks conservation; FAULT_NO_TIMEOUT breaks bounded failure.
- Machine artifacts: component_disasm.txt, component_size.txt.
- Unsupported: physical time, interrupt behaviour, atomic access, real device.

## Actual results (QEMU virt, MODEL)
| Run | Result lines (strong / first divergence / weak) |
|---|---|
| nominal | c18_nominal PASS/-/PASS; c18_diag PASS/-/PASS; c18_pressure PASS/-/PASS; c18_slow_device PASS/-/PASS; c18_missing_event PASS/-/PASS |
| FAULT_BLOCKING | c18_nominal PASS/-/PASS; c18_diag PASS/-/PASS; c18_pressure PASS/-/PASS; c18_slow_device FAIL/1/PASS; c18_missing_event FAIL/0/PASS |
| FAULT_NO_TIMEOUT | c18_nominal PASS/-/PASS; c18_diag PASS/-/PASS; c18_pressure PASS/-/PASS; c18_slow_device PASS/-/PASS; c18_missing_event FAIL/0/PASS |
| FAULT_BOOL_FLAG | c18_nominal PASS/-/PASS; c18_diag PASS/-/PASS; c18_pressure FAIL/1/PASS; c18_slow_device FAIL/1/PASS; c18_missing_event FAIL/-/PASS |
