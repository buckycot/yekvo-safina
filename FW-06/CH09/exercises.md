# Chapter 9 Exercises: From Need to Testable Firmware Behavior
Runs are on QEMU virt with a software mock (`MODEL`).

## Concept 1: requirement or design?
| Statement | Class | Authority needed |
|---|---|---|
| status shall be observable | need | stakeholder |
| poll every iteration | design decision | designer, justified by a requirement |
| READY is bit 3 | hardware fact | hardware contract or RTL (`OPEN`) |
| return TIMEOUT after the allowed bound | requirement | requirement owner; the bound needs a source |
| the trace contained 12 checks | evidence | the recorded run |

## Concept 2: remove the adjectives
1. Each read returns a value or an explicit error. 2. A read finishes within D (`OPEN`: stakeholder) or returns TIMEOUT. 3. An invalid sample, by criterion C (`OPEN`: hardware), is never reported as valid. 4. At most N attempts are made (`OPEN`: N).

## Concept 3: what does the test prove?
Proven: with this model the driver returns SUCCESS when readiness appears on the third poll. Unproven: the register address and bit, real timing, electrical behaviour, and behaviour when readiness never appears.

## Engineering 1: requirement-to-test chain
Need, requirements R1-R3, algorithm and invariant are in `requirements.md`.
| Scenario | Good | Defect | Repaired |
|---|---|---|---|
| ready on attempt 1 | 1/1 | 1/1 | 1/1 |
| ready on attempt 3 | 1/3 | 1/3 | 1/3 |
| ready on attempt 5 | 1/5 | 0/4 | 1/5 |
| ready on never | 0/5 | 0/4 | 0/5 |

Values are result/calls. R1 is observed by the result, R2 and R3 by the call count.

## Engineering 2: contract gap
| Established | Still required from hardware |
|---|---|
| RV32I/ILP32 software profile | register address and width |
| bounded-attempt behaviour of the algorithm | READY bit and polarity |
| testable with an injected `ready()` function | clear-on-read or not, time limit |

The driver receives `ready()` as a parameter, so no address or bit is invented.

## Independent Engineering Build 9
* **Defect:** `-DOFF_BY_ONE`. The usual demo (ready on attempt 3) still passes.
* **First divergence:** attempt 5 gives 0/4 instead of 1/5.
* **Repair:** `i <= max`; all four scenarios rerun.
* **Bounded model:** at most N = 5 calls. It stops being valid if `ready()` itself can block.

**Completion question**
* **Why it exists:** firmware must not wait forever for a device.
* **Promises:** R1-R3.
* **Hardware facts used:** none; readiness is an injected function.
* **Algorithm:** at most N checks, return on the first true one.
* **Where failure is observable:** result and call count at `done()`.
* **Unproven:** register, bit, time limit, behaviour on EduRV-32.
