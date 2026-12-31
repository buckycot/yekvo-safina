# CH01 Trace & Scope Notes

- Given EduRV-32 facts: rst_ni active-low async, reset PC 0x00000000.
- Reset PC vs boot ROM: address 0x00000000 is a platform/SoC fact; whether valid boot ROM sits there is OPEN.
- Calc vs sim vs FPGA timing: wire delay, SDC/XDC constraints, cell library/corners, and synthesis/P&R tool versions differ; always tag source.
- QEMU exclusion: QEMU virt boot at 0x80000000 does NOT prove EduRV-32 reset PC or fetch.
- Build 1 status: OPEN (no EduRV-32 RTL/model delivered).
