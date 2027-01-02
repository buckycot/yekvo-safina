# Chapter 17: firmware architecture

## Concept 1: a HAL folder does not prove abstraction
Abstraction is shown by what has to change when a platform fact changes. A file under hal/ can still leak addresses upward, and an application can still name a register. Check dependencies and repeat the same upper-layer test on a second configuration.

## Concept 2: four kinds of knowledge (publishing one message)
Mechanism: drv.c polls ready and writes data. Platform binding: bsp.c says which registers, mask and polarity. Service meaning: svc.c turns attempts into VALID or STALE. Product policy: app.c decides OPERATING or DEGRADED.

## Concept 3: a mock proves upper-layer behaviour only
The substitute shows how the service and application react to results the interface can return. It does not exercise a real controller, timing, wiring or electrical levels.

## Engineering A: refactor and two configurations
before.c (everything in one function) and the layered code give the same four-event trace on configuration A. Configuration B changes only bsp.c data (other registers, busy bit with inverse polarity); app.c, svc.c and drv.c stay identical and the same test passes.

## Engineering B: state ownership table and illegal mutation
Table in architecture.md. FAULT_CROSS_STATE lets the application write the service state. Detection: actual state differs from the last logged transition (fault_cross_state.log). Repair: only svc_set writes it; rerun.

## Independent Build 17: own the system
- Owners and dependency map: architecture.md.
- Before/after trace and two-configuration result: nominal.log.
- State-transition trace: STATE line in nominal.log.
- Injected dependency defect: FAULT_HIDDEN_PLATFORM. First divergence is static (dependency_fault.txt lists plat_a_tx), then the platform B trace (fault_hidden_platform.log).
- Resource delta: component_size.txt and architecture.md.
- Portability is shown only for two MODEL configurations. No physical board, timing or electrical claim.

## Actual results (QEMU virt, MODEL)
| Run | Result lines (strong / first divergence / weak) |
|---|---|
| nominal | c17_before_A PASS/-/PASS; c17_after_A PASS/-/PASS; c17_after_B PASS/-/PASS; c17_state_owner PASS/-/PASS |
| FAULT_HIDDEN_PLATFORM | c17_before_A PASS/-/PASS; c17_after_A PASS/-/PASS; c17_after_B FAIL/1/PASS; c17_state_owner PASS/-/PASS |
| FAULT_CROSS_STATE | c17_before_A PASS/-/PASS; c17_after_A PASS/-/PASS; c17_after_B PASS/-/PASS; c17_state_owner FAIL/3/PASS |
