#include "../CH10/mmio.h"
#include "plat.h"
/* the shape before refactoring: platform binding, transfer and retry policy in one function */
int before_run(void) {
    const char m[2] = { 'O', 'K' };
    for (int i = 0; i < 2; i++) {
        int sent = 0;
        for (int t = 0; t < 8 && !sent; t++)
            if (mmio_read32((uintptr_t)&plat_a_status) & 1u) { mmio_write32((uintptr_t)&plat_a_tx, (uint8_t)m[i]); sent = 1; }
        if (!sent) return 2;
    }
    return 1;
}
