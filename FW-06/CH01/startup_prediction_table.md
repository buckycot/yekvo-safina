# CH01 Startup Prediction Table (Evidence: MODEL / OPEN)

| Boundary | Prediction | Observation Method | Claim Supported |
|---|---|---|---|
| Power | Rails stabilize before reset release | Supply/PMU monitor (OPEN on board) | Power present only; not clock/boot |
| Clock | Clock toggles at target rate | Clock monitor / STA (OPEN on EduRV-32) | Clock active; not reset release |
| Reset release | rst_ni deasserts asynchronously after settle | Reset waveform / JTAG (OPEN on EduRV-32) | Deassertion only; not fetch |
| First fetch | PC starts at 0x00000000 | Bus/RTL trace (OPEN; QEMU != EduRV-32) | OPEN until RTL arrives |
| Progress | Sequential commit & firmware loop | UART/signature log (OPEN on EduRV-32) | OPEN until RTL/board replay |
