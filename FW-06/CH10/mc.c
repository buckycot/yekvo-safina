#include "mmio.h"
#include "mc.h"
int mc_read_status(const mc_regs_t *r, uint32_t *out) {
    if (!out || (r->status & 3u)) return -1;
    *out = mmio_read32(r->status);
    return 0;
}
int mc_send(const mc_regs_t *r, uint32_t cmd) {
    if (r->command & 3u) return -1;
#ifdef FAULT_WIDTH
    mmio_write8(r->command, (uint8_t)cmd);
#else
    mmio_write32(r->command, cmd);
#endif
#ifdef FAULT_DUP
    mmio_write32(r->command, cmd);
#endif
    return 0;
}
