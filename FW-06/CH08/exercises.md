# Chapter 8 Exercises: Building the C Runtime Before main()
Runs are on QEMU virt (`MODEL`).

## Concept 1: source intent versus runtime state
`static unsigned x;` only states that C expects zero. Missing links: placement in `.bss`, linker boundaries, a startup clear (or a loader guarantee), and an observation that the memory is zero.

## Concept 2: load state versus run state
For `gain`: initial bytes in ROM, destination in RAM, boundaries `__data_start`/`__data_end`/`__data_source`, a copy loop, and the postcondition `gain == 3`. No copy is needed when the image is loaded straight to the run address.

## Concept 3: arrival versus readiness
Reaching `main` proves only that control arrived. Three more observations: `sp` inside owned RAM and aligned, initialised globals hold their values, zero-initialised objects are zero.

## Engineering 1: hostile cold-start test
| Build | Pattern | gain | samples[0] | samples[15] | helper_seen |
|---|---|---|---|---|---|
| app | 0xa5 | 3 | `0x00000000` | `0x00000000` | `0x00000003` |
| app | 0x5a | 3 | `0x00000000` | `0x00000000` | `0x00000003` |
| skip_bss | 0xa5 | 3 | `0xa5a5a5a5` | `0xa5a5a5a5` | `0x00000003` |
| skip_bss | 0x5a | 3 | `0x5a5a5a5a` | `0x5a5a5a5a` | `0x00000003` |
| early_helper | 0xa5 | 3 | `0x00000000` | `0x00000000` | `0xa5a5a5a5` |
| early_helper | 0x5a | 3 | `0x00000000` | `0x00000000` | `0x5a5a5a5a` |
| repaired | 0xa5 | 3 | `0x00000000` | `0x00000000` | `0x00000003` |
| repaired | 0x5a | 3 | `0x00000000` | `0x00000000` | `0x00000003` |

State is read at entry to `main`, before application writes. Omitting the BSS clear: first divergence is the `samples` content.

## Engineering 2: derive the ordering
```
sp -> copy .data -> helper(reads gain) -> main
sp -> clear .bss -------------------------> main
```
Valid: `sp, copy, clear, helper, main` and `sp, clear, copy, helper, main`. Invalid: `sp, helper, copy, clear, main`, because the helper reads `gain` before it is valid.

## Independent Engineering Build 8: make C state true
* **Objects:** `gain` (initialised), `samples` (zeroed), `helper_seen` (written after clearing).
* **Defect:** one ordering violation, `-DEARLY_HELPER`. Predicted and observed: `helper_seen` holds the RAM pattern although `gain` is 3 at `main`.
* **Repair:** call the helper after the copy; `repaired_*.log` equals the good runs.
* **ISA check:** no M or CSR instructions found in `app_disasm.txt`.
* **Claims:** source gives intended values; artifacts give placement; runtime observation gives the `MODEL` state; EduRV-32 behaviour is unproven.
