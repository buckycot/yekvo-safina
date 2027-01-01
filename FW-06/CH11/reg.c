#include "../CH10/mmio.h"
#include "reg.h"
int reg_read(const reg_t *r, uint32_t *out) {
    if (!out || !(r->access & ACC_R) || (r->addr & 3u)) return -1;
    uintptr_t a = r->addr;
#ifdef FAULT_NEIGHBOR
    a += 4u;
#endif
    *out = mmio_read32(a);
    return 0;
}
int reg_write(const reg_t *r, uint32_t v) {
    if (!(r->access & ACC_W) || (r->addr & 3u)) return -1;
#ifndef FAULT_RANGE
    if (v > r->max) return -2;
#endif
    mmio_write32(r->addr, v);
#ifdef FAULT_DUP
    mmio_write32(r->addr, v);
#endif
    return 0;
}
