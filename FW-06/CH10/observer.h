#ifndef OBSERVER_H
#define OBSERVER_H
#include "../CH10/common.h"
typedef struct { uint8_t kind, width; uintptr_t addr; uint32_t data; } ev_t;
static ev_t ev[64];
static unsigned nev;
void obs_record(int kind, uintptr_t addr, unsigned width, uint32_t data) {
    if (nev < 64) { ev[nev].kind = (uint8_t)kind; ev[nev].width = (uint8_t)width; ev[nev].addr = addr; ev[nev].data = data; }
    nev++;
}
/* index of the first event that differs from the prediction, -1 when all match */
static inline int first_div(const ev_t *p, unsigned n) {
    unsigned i;
    for (i = 0; i < n && i < nev; i++)
        if (p[i].kind != ev[i].kind || p[i].width != ev[i].width || p[i].addr != ev[i].addr || p[i].data != ev[i].data) return (int)i;
    return n == nev ? -1 : (int)i;
}
static inline void dump(const char *tag) {
    for (unsigned i = 0; i < nev && i < 64; i++) {
        out_s(tag); out_s(" e"); out_u(i); out_s(ev[i].kind ? " W" : " R"); out_u(ev[i].width);
        out_s(" addr="); out_x((uint32_t)ev[i].addr); out_s(" data="); out_x(ev[i].data); out_c('\n');
    }
}
#define R32(a, d) (ev_t){0, 32, (uintptr_t)(a), (d)}
#define W32(a, d) (ev_t){1, 32, (uintptr_t)(a), (d)}
#endif
