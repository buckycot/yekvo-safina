# Chapter 19: scheduling and why an RTOS exists

## Concept 1
An RTOS gives control over who runs and how tasks wait. Correct timing still depends on the requirement, execution demand, blocking, priorities and observations on the target.

## Concept 2
READY, RUNNING and BLOCKED say whether the scheduler may or does execute a task. VALID or FAULT say what the data or service means. A RUNNING task can hold FAULT data.

## Concept 3
Priority is a preference under a scheduling policy. It should follow from response requirements and blocking relations, not from how important the feature sounds.

## Engineering A: (C, T, D), U and one change
| Activity | C | T | D |
|---|---|---|---|
| acquisition | 1 | 10 | 10 |
| telemetry (per sample) | 3 | 10 | 10 (assumed equal to T) |
| diagnostics | 1 | 48 (assumed minimum gap, from events at 25 and 73) | 10 (assumed) |

The assumed values are modelling assumptions, not book or platform requirements.
U = 1/10 + 3/10 + 1/48 = 0.42 without burst, and 1.19 with a 25 unit step on every third telemetry start (utilization.txt). U does not prove deadlines. Changing one telemetry step to 25 units: the first thing predicted to fail is the start of the next acquisition under the cooperative policy.

## Engineering B: priority inversion
LOW holds the lock, HIGH needs it, MEDIUM does not. Every tick lists running, owner, ready set and blocked set (TICK lines). With priority inheritance HIGH R=5; without it R=11 and the first divergence is tick 2.

## Challenge: migrate the Chapter 18 workload
Same act.c services under coop.c and prio.c.
| Run | Rmax acquisition | Np | Nc | Nq | Nd |
|---|---|---|---|---|---|
| cooperative, burst | 25 | 29 | 20 | 3 | 6 |
| preemptive, burst | 1 | 30 | 20 | 4 | 6 |
Poor policy (telemetry above acquisition) misses the deadline: fault_bad_prio.log. Overhead in this model: 64 task switches over 300 units (switch cost set to 0), 48 bytes of control blocks, code size in component_size.txt. Task stacks and real context switch cost are not modelled (OPEN).

## Independent Engineering Build 19: justify the abstraction
- Problem: a legitimate 25 unit step delays acquisition beyond 10 units in the cooperative loop.
- Simpler option: split the long step into smaller resumable steps. If it can be split, that is cheaper than preemption. The preemptive model is justified only if it cannot be split.
- Preserved: queue policy and conservation identity. Changed: who runs during the long step.
- New risk: interleaving and priority inversion (inversion model above).
- Limit: a step's effect is applied at dispatch, so shared-data races inside a step are not modelled. Everything here is MODEL, not an RTOS port.

## Actual results (QEMU virt, MODEL)
| Run | Result lines (strong / first divergence / weak) |
|---|---|
| nominal | c19_inversion PASS/-/PASS; c19_component_acq PASS/-/PASS; c19_coop_burst_shows_miss PASS/3/PASS; c19_prio_burst PASS/-/PASS; c19_prio_pressure PASS/-/PASS |
| FAULT_NO_PI | c19_inversion FAIL/2/PASS; c19_component_acq PASS/-/PASS; c19_coop_burst_shows_miss PASS/3/PASS; c19_prio_burst PASS/-/PASS; c19_prio_pressure PASS/-/PASS |
| FAULT_BAD_PRIO | c19_inversion PASS/-/PASS; c19_component_acq PASS/-/PASS; c19_coop_burst_shows_miss PASS/3/PASS; c19_prio_burst FAIL/3/PASS; c19_prio_pressure PASS/-/PASS |
