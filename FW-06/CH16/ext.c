#include "../CH10/mmio.h"
#include "ext.h"
int spi_xfer(const ext_regs_t *r, uint8_t tx, uint8_t *rx, uint32_t max_polls) {
    int rc = EXT_TIMEOUT;
#ifdef FAULT_MODE
    mmio_write32(r->cfg, 1u);      /* mode 1 while the device contract is mode 0 */
#else
    mmio_write32(r->cfg, 0u);
#endif
    mmio_write32(r->cs, 1u);       /* 1 = selected (MODEL) */
    mmio_write32(r->tx, tx);
    while (max_polls-- != 0u) {
        if (mmio_read32(r->status) & 1u) { *rx = (uint8_t)mmio_read32(r->rx); rc = EXT_OK; break; }
    }
    mmio_write32(r->cs, 0u);       /* released on success and on timeout */
    return rc;
}
void gpio_drive(const ext_regs_t *r, uint32_t level) {
    mmio_write32(r->out, level);   /* safe value first, then direction (MODEL contract) */
#ifndef FAULT_GPIO_DIR
    mmio_write32(r->dir, 1u);
#endif
}
int i2c_write(const i2c_if_t *bus, uint8_t addr, const uint8_t *data, unsigned n) {
    int rc = EXT_OK;
    bus->start();
    int ack = bus->byte((uint8_t)(addr << 1));
#ifdef FAULT_IGNORE_NACK
    ack = 1;
#endif
    if (!ack) rc = EXT_NACK;
    for (unsigned i = 0; rc == EXT_OK && i < n; i++) {
        ack = bus->byte(data[i]);
#ifdef FAULT_IGNORE_NACK
        ack = 1;
#endif
        if (!ack) rc = EXT_NACK;
    }
    bus->stop();
    return rc;
}
