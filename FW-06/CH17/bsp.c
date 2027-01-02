#include "plat.h"
volatile uint32_t plat_a_status, plat_a_tx, plat_b_status, plat_b_tx;
const plat_cfg_t bsp_a = { (uintptr_t)&plat_a_status, (uintptr_t)&plat_a_tx, 0x01u, 0x01u };
const plat_cfg_t bsp_b = { (uintptr_t)&plat_b_status, (uintptr_t)&plat_b_tx, 0x04u, 0x00u };  /* busy bit, inverse polarity */
