# Chapter 5 Exercises: Memory Is an Address Contract
Memory addresses here are `MODEL` (QEMU virt), not EduRV-32.

## Checkpoints
* **5.1** Two valid 32-bit values can be decoded to ROM, RAM, a device or nothing. Before dereferencing: the memory map, access permissions and width, and who owns the range.
* **5.2** No. `.bss` only needs its size and boundaries in the ELF; startup clears it. Check the section type (NOBITS) with `readelf -S` / `objdump -h`.
* **5.3** The map shows the linker placed `boot_count` in a region called RAM. Writable storage behind that address still needs RTL, simulation or board evidence.
* **5.4** It omits stack frames, any heap, alignment padding and reserved areas such as interrupt or DMA buffers.
* **5.5** No and no. A symbol value is only a number; existence needs platform evidence, and the stored byte needs an observation.

## Concept 1: addressability versus existence
| Claim | Evidence layer |
|---|---|
| Storage exists | RTL or memory-map document, then access observation |
| Region is writable | SoC memory system, write and read-back |
| A device owns it | Address decode in RTL or the platform map |

## Concept 2: image bytes versus runtime bytes
A zero-initialised array needs runtime RAM for every element but the image only records its interval. Here `.bss` is 76 B and is not loaded; startup must write the zeros.

## Concept 3: symbol, address, stored value
`__bss_start` has linker value `0x80010004`. That value denotes an address. The byte stored there is a third thing. In C the symbol is used as `&__bss_start`; reading `__bss_start` as a variable returns the stored content instead of the boundary.

## Engineering 1: section and placement investigation
| Object | Predicted | Observed |
|---|---|---|
| `weighted` | `.text` | `0x80000080` in `.text` |
| `gain_table` | `.rodata` | `0x800000f0`, merged into output `.text` by `link.ld` |
| `gain` | `.data` | `0x80010000`, `.data` = 4 B |
| `samples` | `.bss` | `0x80010004` |
| `local` | register or stack | no symbol; kept in registers or stack (see `app_disasm.txt`) |

Mismatch: `.rodata` has no separate output section because the linker script merges it into `.text`. Section names alone give no hardware ownership.

## Engineering 2: detect an overlap
Intervals and checks are in `memory_budget.txt`. First violated invariant after growing the heap: `heap outside owner`. Repair: restore the heap bound. `.data` and `.bss` sizes come from the artifact; reserved, heap and stack are assumed bounds.

## Independent Engineering Build 5: memory contract
* **Trace:** source object -> section -> address (table above) -> owner: ROM/RAM regions are `MODEL` only.
* **Demand:** image writable bytes = 4; runtime writable = 4 + 76 + 1024 B stack reservation (assumed bound).
* **Defect:** `STACK_SIZE=8192`. Predicted: link fails. Observed in `overlap_link.log`: the ASSERT reports the overlap. Repair: default 1024 B; `repaired.elf` links.
* **Boundary:** software artifacts prove placement and sizes; platform ownership of ROM/RAM is an assumption (`OPEN` for EduRV-32).
