#include <stdint.h>
typedef struct { uintptr_t status, command; } mc_regs_t;   /* platform binding stays outside the component */
int mc_read_status(const mc_regs_t *r, uint32_t *out);
int mc_send(const mc_regs_t *r, uint32_t cmd);
