# Chapter 6 Exercises: The Linker Script Controls the Machine Image
Regions in `link.ld` are `MODEL` values.

## Checkpoint 6.1
The map proves link-time placement. Fetch and execution still need the image loaded into real storage at that address, address decode, and an observed fetch.

## Concept 1: VMA versus LMA
`gain` runs at `0x80010000` (RAM) but its initial bytes are at `0x80000100` (ROM), because RAM is empty at power-on. No split is needed if a loader places initialised data directly in RAM. The evidence is the platform boot path plus program headers.

## Concept 2: successful link versus executable machine
Proven: sections fit the declared regions and symbols resolve. Unproven: RAM exists, is writable, has that capacity, and the image is loaded there.

## Concept 3: alignment is spatial work
Sections of 3 B, 4 B (align 4) and 2 B (align 2). Order 3,4,2: 3 + 1 padding + 4 + 2 = 10 B. Order 4,2,3: 4 + 2 + 3 = 9 B. Source size alone does not give the padding.

## Engineering 1: read the image backward
| Symbol | Address | Output section | Input | Source intent |
|---|---|---|---|---|
| `_start` | `0x80000000` | `.text` | `start.o` `.text.start` | first instructions |
| `main` | `0x800000b4` | `.text` | `app.o` | program entry in C |
| `gain` | `0x80010000` | `.data` | `app.o` | initialised global |
| `samples` | `0x80010004` | `.bss` | `app.o` | zeroed array |

All addresses are linker facts. None is a platform fact.
Raw image to ELF: `app.bin` offset `0x100` holds `03000000`, the load copy of `gain` (`app_image.txt`, `app_program_headers.txt`).

## Engineering 2: region margin
`.data` = 4 B, `.bss` = 76 B, stack reservation 1024 B. Used = 1104 of 8192 B, U = 13.5%, margin 7088 B. With 32 samples: used 1168 B, margin 7024 B. Change 64 B; predicted 64 B. Capacity was not changed.

## Independent Engineering Build 6: build and repair an image
* **Policy:** `.text.start` first, `.rodata` with code, `.data` VMA in RAM / LMA in ROM, `.bss` NOLOAD, stack at top of RAM.
* **Defect:** remove `KEEP(*(.text.start))` and link `app.o` first. Predicted: `_start` leaves the ROM origin. Observed: `_start = 0x8000007c`.
* **Repair:** restore the rule; `_start = 0x80000000` in `repaired.elf`.
* **Categories:** placement is a linker fact; reset PC of EduRV-32 and real ROM/RAM are platform facts (`OPEN`); running it needs execution (done in `MODEL` in Chapter 7).
