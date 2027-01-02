# Dependency map (after)
app.c -> svc.h -> drv.h -> mmio.h ; bsp.c -> plat.h (only file with platform registers)

| Owner | State it may write | Platform facts it knows |
|---|---|---|
| bsp.c | none | register instances, ready mask and polarity |
| drv.c | none (no stored state) | how to poll and write, through plat_cfg_t |
| svc.c | INVALID / VALID / STALE, transition log | none |
| app.c | STARTING / OPERATING / DEGRADED | none |

Dependency scan (nm -u): nominal app.o needs no plat_ symbol; faulty app.o needs plat_a_tx.

## Change locality for "switch platform A to B"
Before: the edit is inside the one function that holds everything (1 of 1 module, L = 0).
After: only the binding changes (bsp.c, 1 of 4 modules, L = 0.75). Module counting is mine; this is not a quality score.

## Build resource delta (bytes: text, data, bss)
before.o = (176, 0, 0)
bsp+drv+svc+app = (392, 0, 16)
before.c has no service state or transition log, so the two are not feature-identical. The layered form costs more code here.
