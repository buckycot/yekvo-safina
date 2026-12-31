# Day 2 summary (SAFINA-D02)

Coverage: Book 1 Chapters 5-9. Cumulative: Chapters 0-9 of 21.
Status: OPEN, ready for review.

## Done
| Chapter | Lab result (QEMU virt, MODEL) | Evidence |
|---|---|---|
| 5 Memory contract | Stack overlap caught by the linker, then repaired | `../CH05/` |
| 6 Linker script | Capacity and placement defects (including missing KEEP) observed, then repaired | `../CH06/` |
| 7 _start | Short .bss clear and skipped .data copy observed, then repaired | `../CH07/` |
| 8 C runtime | Skipped .bss clear and early helper call tested with pre-filled RAM, then repaired | `../CH08/` |
| 9 Requirements | Bounded wait (N = 5); off-by-one observed, then repaired | `../CH09/` |

Exercise index: `../../evidence/safina/day-02/index.md`

## Demonstration
Start-up to main() with .data and .bss checked in GDB: `../CH07/good.gdb`, `../CH07/end.gdb`.

## Limits of the evidence
QEMU virt is not EduRV-32. No claim about EduRV-32 memory map, timing, peripherals or hardware.

## Plan for OPEN items
| Open item | Closes when |
|---|---|
| EduRV-32 RTL/model and memory map | Controlled source is available; rerun Chapters 5-9 on it |
| Real deadline for the bounded wait | Clock and cycle data are available |
| Review | Reviewer is assigned and has checked the evidence |
| Chapters 10-20 | Day 3 and Day 4 work |
