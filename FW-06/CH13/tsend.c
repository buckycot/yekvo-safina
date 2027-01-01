#include "../CH10/mmio.h"
#include "tsend.h"
/* Boundary rule: READY and expiry in the same observation gives TIMEOUT (submit only before the deadline). */
int uart_send_timed(const uart_t *u, uintptr_t counter, uint8_t byte, uint32_t timeout_ticks, uint32_t max_polls) {
    if (!uart_valid(u) || !counter) return UART_ERR_CONTRACT;
    uint32_t start = mmio_read32(counter);
#ifdef FAULT_SUBMIT_FIRST
    mmio_write32(u->tx_addr, byte);
#endif
    while (max_polls-- != 0u) {   /* second bound in case the counter stops */
        uint32_t now = mmio_read32(counter);
        uint32_t s = mmio_read32(u->status_addr);
        if (tb_elapsed(start, now, 32u) >= timeout_ticks) return UART_ERR_TIMEOUT;
        if ((s & u->ready_mask) == u->ready_value) { mmio_write32(u->tx_addr, byte); return UART_OK; }
    }
    return UART_ERR_TIMEOUT;
}
uint64_t tb_read64(uintptr_t lo, uintptr_t hi) {
#ifdef FAULT_TEAR
    uint32_t l = mmio_read32(lo);
    uint32_t h = mmio_read32(hi);
#else
    uint32_t h, l;
    do { h = mmio_read32(hi); l = mmio_read32(lo); } while (h != mmio_read32(hi));   /* MODEL coherency rule */
#endif
    return ((uint64_t)h << 32) | l;
}
