# Day 2 contracts and facts (Book 1 Chapters 5-9)

Source: Kuntjoro Pinardi, EduRV-32 Firmware Engineering, Publisher Edition v1.1.

## KNOWN (controlled EduRV-32 profile, pp. 13-14, 22, 28)
- RV32I, 37 instructions, ILP32, little-endian, no M extension
- Reset `rst_ni`: active-low, asynchronous; reset PC 0x00000000

## MODEL (used in the labs only)
- QEMU generic virt, RAM from 0x80000000
- Memory regions and sizes in each `CHxx/link.ld`

## Contracts used
- Start-up: stack set, .data copied, .bss cleared before C code depends on them (Chapters 7-8)
- Bounded wait R1-R3: `../CH09/requirements.md`

## OPEN
- EduRV-32 memory map, ROM/RAM and device addresses
- Clock frequency, READY register and bit, real time limit
