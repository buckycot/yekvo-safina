# Chapter 7 Exercises: _start Owns the First Instructions
Runs are on QEMU virt (`MODEL`).

## Concept 1: four startup claims
| Claim | Establishes | Does not imply |
|---|---|---|
| ELF entry point | a field in the file names `_start` | hardware fetches there |
| Correct reset-visible bytes | instructions are present at the reset address | they execute |
| First committed instruction | execution started | the runtime state is complete |
| C handoff | `main` reached | every global was initialised correctly |

## Concept 2: load state and run state
`unsigned gain = 3` is the source initialiser; the value 3 is stored in ROM (LMA); `gain` lives in RAM (VMA); C sees 3 only after the copy. A copy is required when LMA differs from VMA, which the linker script and platform boot path decide.

## Concept 3: a boundary is not an object
`__bss_end` is the first address outside `[start, end)`. The loop runs while `p < __bss_end`. Using `<=` would write one element past the interval; subtracting one element from the end leaves one uncleared.

## Engineering 1: trace one object from image to C
| Object | Section | Startup action | At `main` |
|---|---|---|---|
| `gain` | `.data` `0x80010000` | copy from `0x80000100` | 3 |
| `samples` | `.bss` `0x80010004` | clear | first 0, last 0 |

Expected values matched (`good.log`). The instruction-by-instruction path is in `reset_to_main_trace.log`.

## Engineering 2: break one prerequisite (BSS clearing)
* **Defect:** `-DSHORT_BSS`. Predicted: last word of `.bss` keeps the pattern.
* **Observed:** last word (`tail`) = `0xa5a5a5a5` (`short_bss.log`), read before any application write, so it is not a C bug.
* **Repair:** full interval; `repaired.log` shows 0, and `gain` is still 3.

## Independent Engineering Build 7: earn the right to call C
* **Dependency graph:** `sp` -> copy `.data` -> clear `.bss` -> call helper -> `main`.
* **Observed at handoff:** `sp = 0x80012000`, `gain = 3`, `.bss` zero; at `hang`, `result = 25`.
* **Defect:** `-DSKIP_DATA`. First divergence: `gain = 0xa5a5a5a5` at entry to `main`. Repair verified in `repaired.log`.
* **Cost:** 1 word copied and 19 words cleared (static count, not time).
* **Unsupported:** EduRV-32 reset behaviour, real memory, timing.
