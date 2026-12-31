# Chapter 1 Exercises: What Happens When Power Is Applied?

### Concept 1: Where does execution really begin?
* **Platform power present:** steady rail voltage; does not prove clock, reset release, or fetch.
* **Usable clock:** clean toggling at target boundary; does not prove reset release, valid mapping, or commit.
* **Reset released:** `rst_ni` deasserts asynchronously from controlled state; does not prove ROM response or commit.
* **First fetch attempted:** read transaction at reset address; does not prove valid opcode or commit.
* **Architectural progress:** observed state transition (QEMU `MODEL` smoke run shows `$1 = 42`, not EduRV-32 silicon); does not prove C runtime, UART, or board behavior.

### Concept 2: Reset vector versus memory
* **Reset PC (`0x00000000`):** processor/core contract (EduRV-32 baseline).
* **Boot ROM at `0x00000000`:** SoC/platform memory map and contents; requires memory map/ROM RTL plus bus trace returning expected instruction words.

### Concept 3: Model versus measurement
* Differences across `2.4 µs` calculation, RTL simulation, and FPGA measurement can come from timing/stall assumptions, SDC/XDC constraints and corners, or instrumentation/windowing. Keep provenance separate for auditability.

### Engineering 1: Startup prediction table
| Causal boundary | Prediction | Observation method | Claim supported |
|---|---|---|---|
| Power and reset state | Supply steady while `rst_ni` held low | Supply monitor, reset waveform (`OPEN`) | Power/reset state only; `OPEN` |
| Clock | Clock toggles before reset release | Clock monitor / STA (`OPEN`) | Clock active only; `OPEN` |
| Reset release | `rst_ni` goes high and stays high | Reset waveform (`OPEN`) | Release only, not fetch; `OPEN` |
| First fetch (`0x00000000`) | PC starts at `0x00000000` | Bus/RTL trace (`OPEN`; QEMU `virt` != EduRV-32) | Unsupported for EduRV-32 |
| Architectural progress | Sequential commit / firmware loop | UART/signature or GDB (`MODEL` in QEMU) | QEMU model only; EduRV-32 `OPEN` |

### Engineering 2: Diagnose from a trace
* **Predicted sequence:** power good -> usable clock -> `rst_ni` released -> `PC = 0x00000000` -> first fetch -> commit -> progress marker.
* **Actual (EduRV-32):** no startup trace available; `k*` cannot be reported (`OPEN`/`BLOCKED`).

### Independent Engineering Build 1: Prove That Execution Begins
* **Boundary of proof:** stops at the core reset contract (`rst_ni`, `0x00000000`); EduRV-32 startup execution remains `OPEN`/`BLOCKED`.
* **Controlled defect / repair / re-observation:** done on a toy model only (see Additions); EduRV-32 NOT RUN. `CH00` wrapper fault and `CH04` ABI fault are separate exercises and do not prove startup.

## Additions

### Concept 1: observation for each claim
| Claim | Observation that could support it | Still does not prove |
|---|---|---|
| Platform power present | Supply rail measurement | A usable clock |
| Usable clock | Clock measured at the core input | Reset release |
| Reset released | `rst_ni` waveform goes high and stays high | A fetch |
| First fetch attempted | Instruction read request at `0x00000000` on the bus | Correct instruction or execution |
| Architectural progress | Register, PC or UART state change caused by an instruction | Correct C runtime or board behaviour |

### Engineering 2: startup trace (`TOY MODEL`, not EduRV-32)
* Prediction: `startup_prediction.txt`. Trace: `startup_nominal.trace` (reset state, PC, instruction, `a0`).
* Observed: `pc=00000000` during reset, then `00000004` with `a0=42`. All observations match the prediction.
* Supported: the toy model starts at its configured reset PC and executes its ROM word. Nothing about EduRV-32 RTL or ROM.

### Independent Engineering Build 1 (`TOY MODEL` only)
* Defect: `RESET_PC=00000004` (`startup_fault.trace`). First divergence: PC during reset. `a0` stays 0.
* Repair: `RESET_PC=00000000` (`startup_repaired.trace`) is identical to the nominal trace.
* Ownership: the reset PC value belongs to the core contract; ROM contents belong to the SoC/platform. Both stay `OPEN` for EduRV-32.
