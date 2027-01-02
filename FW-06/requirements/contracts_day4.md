# Day 4 contracts and facts (Book 1 Chapters 16-20, pp. 165-209)
Source: Kuntjoro Pinardi, EduRV-32 Firmware Engineering, Publisher Edition v1.1.

## KNOWN
RV32I, ILP32, little-endian (controlled profile from earlier chapters)

## MODEL (defined for these labs only)
- SPI device mode 0, command 0xA5, CS 1 = selected, 1 MHz clock used only for the 8 us figure (CH16)
- GPIO: pin is driven only when dir=1; I2C target address 0x50 (CH16)
- Platform A: ready bit0=1. Platform B: busy bit2=0 means ready (CH17)
- Time in abstract units; acquisition period and deadline 10; telemetry timeout 40; queue 4, reject newest (CH18)
- Fixed priority scheduler, optional priority inheritance, switch cost 0 (CH19)
- Send timeout 30 ticks, counter +10 per status read (CH20)

## OPEN
EduRV-32 peripheral map, clock, timer, interrupt and context-switch mechanisms, atomic access, physical timing
