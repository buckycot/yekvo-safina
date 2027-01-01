# Day 3 contracts and facts (Book 1 Chapters 10-15, pp. 111-164)
Source: Kuntjoro Pinardi, EduRV-32 Firmware Engineering, Publisher Edition v1.1.

## KNOWN
RV32I, ILP32, little-endian (controlled profile from earlier chapters)

## MODEL (defined for these labs only)
- Command/status pair (CH10); DEMO, ID (ro), CTRL (wo), THRESH 0..1023 (CH11)
- UART: ready bit 0, one data register, 8N1 at 9600 for the timing example (CH12)
- Timebase: 32-bit counter, +10 ticks per status read; timeout wins at the boundary (CH13)
- Event source E/P/H/A, level sensitive (CH14)
- CTRL fields EN[0], MODE[6:4], DIV[15:8], EVENT[31] W1C; MODE latched on enable (CH15)
- QEMU virt RAM 0x80000000, UART 0x10000000 and test device 0x100000 used only to run and print

## OPEN
EduRV-32 peripheral map, reset values, side effects, clock, timer, interrupt mechanism
