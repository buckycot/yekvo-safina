#include "../CH10/mmio.h"
#include "../CH13/tsend.h"
#include "drv.h"
int drv_encode(uint32_t mode, uint32_t div, uint32_t *out) {
    if (mode > 5u || div == 0u || div > 255u) return DRV_BAD_ARG;   /* MODEL: 6,7 reserved; DIV 0 illegal */
    *out = ((mode << MODE_SHIFT) & MODE_MASK) | ((div << DIV_SHIFT) & DIV_MASK);
    return DRV_OK;
}
int drv_init(drv_t *d, uint32_t mode, uint32_t div, uint32_t timeout_ticks, uint32_t max_polls) {
    uint32_t v;
    if (!d || !d->valid) return DRV_OPEN_CONTRACT;
    if (d->state != DRV_UNINIT) return DRV_BAD_STATE;
    if (drv_encode(mode, div, &v) != DRV_OK) return DRV_BAD_ARG;
    d->state = DRV_CONFIGURING;
    uint32_t r = mmio_read32(d->ctrl) & ~(MODE_MASK | DIV_MASK | CTRL_EN);
#ifndef FAULT_RMW
    r &= ~EVENT_W1C;               /* write 0 to W1C: keeps the pending event */
#endif
#ifdef FAULT_ORDER
    mmio_write32(d->ctrl, r | CTRL_EN);
    mmio_write32(d->ctrl, r | v | CTRL_EN);
#else
    mmio_write32(d->ctrl, r | v);
    mmio_write32(d->ctrl, r | v | CTRL_EN);
#endif
    uint32_t start = mmio_read32(d->counter);
    while (max_polls-- != 0u) {
        uint32_t s = mmio_read32(d->status);
        uint32_t now = mmio_read32(d->counter);
        if (tb_elapsed(start, now, 32u) >= timeout_ticks) break;   /* expiry wins at the boundary */
        if (s & 1u) { d->state = DRV_READY; return DRV_OK; }
    }
    d->state = DRV_ERROR;
    return DRV_TIMEOUT;
}
int drv_take_event(drv_t *d, int *had_event) {
    if (d->state != DRV_READY || !had_event) return DRV_BAD_STATE;
    uint32_t r = mmio_read32(d->ctrl);
    *had_event = (r & EVENT_W1C) != 0u;
    if (*had_event) mmio_write32(d->ctrl, r);   /* writing 1 clears EVENT, RW fields are rewritten unchanged */
    return DRV_OK;
}
void drv_reset(drv_t *d) { d->state = DRV_UNINIT; }   /* only documented MODEL recovery */
