#include <stdint.h>
typedef struct { uintptr_t status_addr, tx_addr; uint32_t ready_mask, ready_value; int valid; } uart_t;
enum { UART_OK = 0, UART_ERR_CONTRACT = 1, UART_ERR_TIMEOUT = 2 };
static inline int uart_valid(const uart_t *u) { return u && u->valid && u->status_addr && u->tx_addr && u->ready_mask; }
int uart_putc_polling(const uart_t *u, uint8_t byte, uint32_t budget);
