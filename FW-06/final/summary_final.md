# FW-06 final summary, Book 1 Chapters 0-20
| Chapter | Topic | Work |
|---|---|---|
| 0 | A pin has no meaning yet | `../CH00/` |
| 1 | What happens at power up | `../CH01/` |
| 2 | The RISC-V machine | `../CH02/` |
| 3 | Source code to RISC-V | `../CH03/` |
| 4 | Registers, stack, ABI | `../CH04/` |
| 5 | Memory as an address contract | `../CH05/` |
| 6 | Linker script | `../CH06/` |
| 7 | _start | `../CH07/` |
| 8 | C runtime before main | `../CH08/` |
| 9 | Need to testable firmware | `../CH09/` |
| 10 | Memory-mapped I/O | `../CH10/` |
| 11 | MMIO in practice | `../CH11/` |
| 12 | UART | `../CH12/` |
| 13 | Timer and timebase | `../CH13/` |
| 14 | Interrupts | `../CH14/` |
| 15 | Drivers from datasheets | `../CH15/` |
| 16 | GPIO, SPI, I2C | `../CH16/` |
| 17 | Firmware architecture | `../CH17/` |
| 18 | Concurrency before an RTOS | `../CH18/` |
| 19 | Scheduling and RTOS | `../CH19/` |
| 20 | Trustworthy firmware | `../CH20/` |

## Demonstration (Day 4 gate)
Run CH18 nominal.log and CH19 nominal.log: three activities make progress, waits are bounded, event accounting is consistent, and injected faults are detected (fault_*.log). CH20: a defect that passes the normal demo is caught by the terminal-state check.

## Evidence limits
All hardware behaviour is modelled and run on QEMU virt. Response times are MODEL units, observed maxima only, not WCET. Nothing here is an EduRV-32 register, clock, interrupt, timer, pin or physical measurement. Predictions were written after a trial run.

## Plan to close OPEN items
| OPEN item | Needed to close | Then |
|---|---|---|
| EduRV-32 RTL/model and register map | controlled source with revision | rebind BSP, rerun all chapter tests |
| Clock, timer, interrupt and trap entry | controlled platform evidence | add target tests for latency and context save |
| Pins, SPI/I2C devices | board and device specification | protocol trace and measurement |
| RTOS port, stacks, switch cost | timer, trap and context-switch facts | port and repeat the CH19 comparison |
| Independent review | reviewer assignment | replay from manifest commands |
