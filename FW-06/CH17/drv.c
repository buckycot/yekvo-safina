#include "../CH10/mmio.h"
#include "drv.h"
int drv_putc(const plat_cfg_t *c, uint8_t byte, uint32_t budget) {
    while (budget-- != 0u) {
        if ((mmio_read32(c->status) & c->ready_mask) == c->ready_value) { mmio_write32(c->data, byte); return DRV_IO_OK; }
    }
    return DRV_IO_TIMEOUT;
}
