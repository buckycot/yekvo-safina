# Chapter 16: GPIO, SPI, I2C

## Concept 16.1: controller "complete" but the device did not respond
| Claim | Observation that can answer it |
|---|---|
| Software requested the intended operation | MMIO trace (config, CS, TX write) |
| Controller accepted and finished it | controller status |
| The correct events appeared on the interface | pin or protocol trace (modelled here) |
| Levels and edges were electrically valid | physical measurement with board evidence (OPEN) |
| The device accepted the command | device response read under its specification |

## Concept 16.2: output bit correct, pin claim unsupported
The bit lives in the controller. The pin also depends on ownership or multiplexing, direction, pad mapping, drive type, polarity and electrical setup. I would look for those fields before changing code. c16_gpio under FAULT_GPIO_DIR shows out=1 while the pin is not driven.

## Concept 16.3: invariants that stay protocol specific
SPI: data is stable around the sampling edge of the agreed mode and the whole word stays inside one chip-select window. I2C: data continues only after ACK; a NACK ends the data phase and the bus is returned to idle. A shared status/timeout type can carry the result, but not these rules.

## Engineering 16.4: SPI model with independent observer
Component ext.c, controller and device model plus observer in test.c. Transaction 0xA5. FAULT_MODE: status completes and the driver returns OK, but the trace diverges at event 1 and the device accepts nothing (fault_mode.log). Repair: mode 0, rerun (repaired.log). Ideal serial interval with a defined 1 MHz MODEL clock: 8 us. It excludes setup, CS timing and software time.
A stuck controller ends in EXT_TIMEOUT with CS released, and the next transfer succeeds.

## Engineering 16.5: I2C NACK
Address 0x51 gets NACK; no data byte is sent, STOP is issued, and the next transaction to 0x50 succeeds. Bits: 29 for the nominal write (1 + 9x3 + 1), 11 for the NACK case. The count describes events in the teaching model; it proves nothing about time, clock stretching, arbitration or electrical behaviour.

## Independent Engineering Build 16: own one end-to-end path
Path: SPI command to a modelled device.
- Invariant: one accepted command per successful call, CS released on every exit.
- Intended: send 0xA5 in mode 0. Controller: config, CS, TX, status. External boundary: event trace and device accept counter.
- Recovery: bounded polling, release CS, return TIMEOUT.
- Defect: wrong mode. MMIO and status look plausible, device result is wrong. First divergence: event 1.
- Regression: Chapter 15 driver tests (regression_ch15.log).
- Unsupported: any EduRV-32 SPI/I2C/GPIO controller, pin, clock, waveform or device.

## Actual results (QEMU virt, MODEL)
| Run | Result lines (strong / first divergence / weak) |
|---|---|
| nominal | c16_spi PASS/-/PASS; c16_spi_timeout PASS/-/PASS; c16_spi_after_timeout PASS/-/PASS; c16_gpio PASS/-/PASS; c16_i2c_ack PASS/-/PASS; c16_i2c_nack PASS/-/PASS; c16_i2c_after_nack PASS/-/PASS |
| FAULT_MODE | c16_spi FAIL/1/PASS; c16_spi_timeout PASS/-/PASS; c16_spi_after_timeout FAIL/1/PASS; c16_gpio PASS/-/PASS; c16_i2c_ack PASS/-/PASS; c16_i2c_nack PASS/-/PASS; c16_i2c_after_nack PASS/-/PASS |
| FAULT_IGNORE_NACK | c16_spi PASS/-/PASS; c16_spi_timeout PASS/-/PASS; c16_spi_after_timeout PASS/-/PASS; c16_gpio PASS/-/PASS; c16_i2c_ack PASS/-/PASS; c16_i2c_nack FAIL/3/PASS; c16_i2c_after_nack PASS/-/PASS |
| FAULT_GPIO_DIR | c16_spi PASS/-/PASS; c16_spi_timeout PASS/-/PASS; c16_spi_after_timeout PASS/-/PASS; c16_gpio FAIL/0/PASS; c16_i2c_ack PASS/-/PASS; c16_i2c_nack PASS/-/PASS; c16_i2c_after_nack PASS/-/PASS |
