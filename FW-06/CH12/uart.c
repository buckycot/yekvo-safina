#include "../CH10/mmio.h"
#include "uart.h"
int uart_putc_polling(const uart_t *u, uint8_t byte, uint32_t budget) {
    if (!uart_valid(u)) return UART_ERR_CONTRACT;
#ifdef FAULT_PREMATURE
    mmio_write32(u->tx_addr, byte);
#endif
    while (budget-- != 0u) {
        uint32_t s = mmio_read32(u->status_addr);
        if ((s & u->ready_mask) == u->ready_value) { mmio_write32(u->tx_addr, byte); return UART_OK; }
    }
    return UART_ERR_TIMEOUT;
}
