#include <stdint.h>
#include "../CH12/uart.h"
static inline uint32_t tb_elapsed(uint32_t start, uint32_t now, unsigned bits) {
    uint32_t m = bits >= 32u ? 0xFFFFFFFFu : ((1u << bits) - 1u);
    return (now - start) & m;
}
int uart_send_timed(const uart_t *u, uintptr_t counter, uint8_t byte, uint32_t timeout_ticks, uint32_t max_polls);
uint64_t tb_read64(uintptr_t lo, uintptr_t hi);
