# Chapter 20: trustworthy firmware

## Concept 1
A passing test is what happened under the tested inputs, configuration and observer. It says nothing about conditions or failures it did not exercise.

## Concept 2
A driver writes the same command twice to an idempotent target: the final value is right but the "exactly one submission" contract is broken. Here: a late completion gives a plausible SUCCESS after TIMEOUT was already decided.

## Concept 3
MODEL: behaviour of the written model. FPGA: behaviour of the implemented prototype. Physical measurement: the signal or quantity observed with that instrument and setup. They answer different questions; one does not replace another.

## Engineering A: one earlier capability (Chapter 15 driver)
Claim: init keeps a pending EVENT bit. Conditions: CTRL model with W1C bit 31. Observation: CTRL after init and the write trace. Defect: read-modify-write that writes 1 back to EVENT (ch15_fault_rmw.log). Repair: ch15_repaired.log. Minimum regression for a change in drv.c only: the Chapter 15 tests; add Chapter 13 if tb_elapsed changes.

## Engineering B: rewrite one quantitative result
Before: "acquisition is responsive". After: "In the Chapter 18 MODEL, nominal workload (device delay 6, horizon 200 units), the maximum observed acquisition response was 1 units against a deadline of 10. This is an observed maximum, not WCET, and units have no physical meaning." For a target claim: timer frequency, measured release and finish on hardware, interrupt load, and a worst-case argument.

## Challenge: end-to-end trust argument
Service: report queued samples over a UART path (meas.c with the Chapter 12 uart_t, Chapter 13 timed send and Chapter 18 queue, linked into one image).
| Item | Content |
|---|---|
| Requirement | every accepted sample is sent once or counted dropped; TIMEOUT never becomes SUCCESS later |
| HW/FW contract | ready bit 0, one data write per sample, counter +10 per status read (MODEL) |
| Algorithm invariant | Np = Nc + Nq + Nd; one terminal transition per operation |
| Artifact observation | component_disasm.txt, component_size.txt, nominal_header.txt |
| Purposeful failure | FAULT_LATE_OVERWRITE |
| Recovery | expire, count the sample as dropped, next sample succeeds |
| Quantitative bound | timeout 30 ticks and at most 16 polls per send |
| Regression dependency | uart.c, tsend.c, act.c, meas.c |
| Open | EduRV-32 UART and timer, clock, interrupts, real device, physical timing |

## Independent Engineering Build 20: defend a product claim
- Claim: as in the requirement row, for this MODEL and these scenarios only.
- Defect that survives a shallow demo: late overwrite. c20_demo_normal passes with it, c20_terminal fails (fault_late_overwrite.log).
- First divergence: the second terminal transition.
- Repair: op_complete returns unless PENDING. Rerun: repaired.log, plus Chapters 10-19 (regression_ch*.log).
- Reproduce: commands are listed in evidence/safina/day-04/manifest.json.

## Actual results (QEMU virt, MODEL)
| Run | Result lines (strong / first divergence / weak) |
|---|---|
| nominal | c20_demo_normal PASS/-/PASS; c20_terminal PASS/-/PASS; c20_recovery PASS/-/PASS; c20_conservation PASS/-/PASS |
| FAULT_LATE_OVERWRITE | c20_demo_normal PASS/-/PASS; c20_terminal FAIL/1/PASS; c20_recovery PASS/-/PASS; c20_conservation PASS/-/PASS |
