# Chapter 2 Exercises: The RISC-V Machine

### Concept 1: Which layer owns the claim?
| Item | Layer | Source that owns it |
|---|---|---|
| `x5` | ISA (`t0` is ABI alias) | RISC-V ISA / psABI |
| `add` | ISA | RV32I specification |
| Reset PC (`0x00000000`) | Processor implementation | EduRV-32 baseline contract |
| UART base | SoC/platform | Platform memory map (`OPEN`) |
| FPGA pin | Board | Schematic / XDC constraints (`OPEN`) |
| Byte order (little-endian) | ISA / baseline | EduRV-32 / RISC-V base |

### Concept 2: State transition versus implementation
* `add rd, rs1, rs2`: `x[rd] = (x[rs1] + x[rs2]) mod 2^32`, `PC = PC + 4`.
* Abstracts away pipeline stages, cycle count, forwarding, and bus waits.
* `x0 = 0` is architectural (software relies on it on every compliant implementation); claiming a specific circuit/wiring mechanism requires RTL/schematic evidence.

### Concept 3: Bytes of `0xA1B2C3D4`
* Ascending little-endian bytes: `D4`, `C3`, `B2`, `A1`.
* Reconstruction: `(0xA1 << 24) | (0xB2 << 16) | (0xC3 << 8) | 0xD4 = 0xA1B2C3D4`.
* Does not prove bus width, alignment/trap behavior, wait states, or EduRV-32 RAM contents.

### Engineering 1: Minimum of four signed integers (`min4.c`)
* **Prediction (`min4_prediction.txt`):** value access/spills, signed comparisons, selection/update, control flow.
* **Observed (`min4_result.md`, `MODEL`):** `-O0` has 29 instructions, 48-byte frame, leaf saving `x8`, `3x bge`; `-O2` has 9 instructions, no frame, `3x bge`, reordered comparisons (`c/d`, then `b`, then `a`).
* **Open items:** CPI, EduRV-32 clock, and target execution (`OPEN`).

### Engineering 2: Register-register encoding
| Field | `add x10,x11,x12` | `add x5,x11,x12` |
|---|---|---|
| `funct7` / `rs2` / `rs1` / `funct3` | `0000000` / `01100` / `01011` / `000` | same |
| `rd` | `01010` | `00101` |
| `opcode` | `0110011` | `0110011` |
| Hex | `00c58533` | `00c582b3` |

Only `rd` changes (recorded as observation; no pre-run hex prediction file).

### Build 2: Machine-model card
* See `machine_model_card.md`: RV32I, `ILP32`, little-endian, `x0 == 0` invariant, load/store separation, rejected timing claim, and `OPEN` platform/MMIO/timing items (`MODEL`).

## Additions

### Build 2: addition to the model card
* Load/store example: to increment a word in memory, `lw t0, 0(a0)`, `addi t0, t0, 1`, `sw t0, 0(a0)`. No RV32I arithmetic instruction works on memory directly.
* Rejected claim "byte order proves target memory timing": first divergence is that the ISA contract defines byte order, not access latency. Owner would be the SoC memory system; no controlled source is available, so it stays `OPEN`.
