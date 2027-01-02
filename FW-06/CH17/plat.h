#ifndef PLAT_H
#define PLAT_H
#include <stdint.h>
typedef struct { uintptr_t status, data; uint32_t ready_mask, ready_value; } plat_cfg_t;
extern volatile uint32_t plat_a_status, plat_a_tx, plat_b_status, plat_b_tx;   /* MODEL registers */
extern const plat_cfg_t bsp_a, bsp_b;
#endif
