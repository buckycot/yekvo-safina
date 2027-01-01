#include <stdint.h>
enum { ACC_R = 1, ACC_W = 2 };
typedef struct { uintptr_t addr; uint8_t access; uint32_t max; } reg_t;
int reg_read(const reg_t *r, uint32_t *out);
int reg_write(const reg_t *r, uint32_t v);
