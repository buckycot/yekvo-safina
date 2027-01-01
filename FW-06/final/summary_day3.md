# Day 3 summary (SAFINA-D03)
Coverage: Book 1 Chapters 10-15. Cumulative: Chapters 0-15 of 21. Status: OPEN, ready for review.

| Chapter | Lab result (QEMU virt, MODEL) |
|---|---|
| 10 MMIO component | wrong width and duplicate write detected, repaired |
| 11 Register contract | wrong register, duplicate write, out-of-range write detected, repaired |
| 12 UART sequence | premature write detected although the final byte was correct |
| 13 Timebase | submit-before-timeout-check and torn 64-bit read detected, repaired |
| 14 Interrupt model | missing completion detected; lost update shown |
| 15 Driver | W1C read-modify-write hazard and reversed order detected, repaired |

Index: `../../evidence/safina/day-03/index.md`

## Limits
Models only. No EduRV-32 address, clock, UART, timer or interrupt fact is claimed. Trap entry and context save are not tested.
Each chapter builds its own test image. Earlier components are re-tested, but they are not yet linked into one accumulated firmware image (OPEN).
Chapter 11 transfer used a self-written register contract (OPEN).

## Plan for OPEN items
Rerun on controlled EduRV-32 RTL/model when available; reviewer to be assigned; Chapters 16-20 on Day 4.
