#include "plat.h"
enum { DRV_IO_OK, DRV_IO_TIMEOUT };
int drv_putc(const plat_cfg_t *c, uint8_t byte, uint32_t budget);
