#include <stdint.h>
typedef struct { uintptr_t cfg, cs, tx, status, rx, dir, out; } ext_regs_t;
typedef struct { void (*start)(void); int (*byte)(uint8_t b); void (*stop)(void); } i2c_if_t;  /* byte returns 1 = ACK */
enum { EXT_OK, EXT_TIMEOUT, EXT_NACK };
int spi_xfer(const ext_regs_t *r, uint8_t tx, uint8_t *rx, uint32_t max_polls);
void gpio_drive(const ext_regs_t *r, uint32_t level);
int i2c_write(const i2c_if_t *bus, uint8_t addr, const uint8_t *data, unsigned n);
