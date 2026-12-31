# Chapter 0 Exercises: A Pin Has No Meaning Yet

### Checkpoint 0.1: Compiled `LED_REG`
* **Established by compilation:** C syntax/types are valid and the compiler can emit machine-level accesses for the symbol.
* **Not established:** peripheral existence, address decode, RTL state/registers, wrapper/XDC routing, or physical LED behavior.

### Concept (§0.12): `irq`, `ready`, and `tx`
* **`irq` (suggests, does not prove):** active interrupt source wired to controller, priority/masking/latency bounds, and ISR execution. *Artifacts:* IRQ map, bus/IRQ trace, ISR log.
* **`ready` (suggests, does not prove):** peer readiness on that cycle, no downstream deadlock/stall, and valid/settled bus data. *Artifacts:* handshake contract, cycle-accurate waveform, bus log.
* **`tx` (suggests, does not prove):** active TX state machine, firmware writes reaching an external pin, and matching baud/framing/voltage. *Artifacts:* TX RTL + decode, wrapper/XDC constraints, simulation/serial capture.

### Engineering (§0.12): Signal `q` trace (`MODEL` / `OPEN`)
* **Chain:** `output reg q` -> driver (`rst_n`, `we`, `d`) -> wrapper (`assign pin = q`) -> simulation observation (`nominal.trace`).
* **First unsupported link (`OPEN`):** no evidence of software write/address decode asserting `we`, and no XDC/board measurement for a physical pin claim.

### Challenge (§0.12): Mapping fault and repair (`pin_fault.v` / `repaired.trace`)
* **Prediction & divergence:** breaking/forcing the pin mapping shifts the state-to-pin boundary (`q` vs. `pin`), then recovers in `repaired.trace`.
* **Why the final symptom alone is not enough:** silent/unchanged output can come from decode failure, missing state update, wrapper disconnect, or instrumentation; without first divergence, ownership stays ambiguous.
