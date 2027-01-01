#ifndef MMIO_H
#define MMIO_H
#include <stdint.h>
/* TRACE build adds device-model and observer hooks around the same load/store. */
#ifdef TRACE
void dev_pre(int kind, uintptr_t addr);
void obs_record(int kind, uintptr_t addr, unsigned width, uint32_t data);
void dev_post(int kind, uintptr_t addr, uint32_t data);
#define PRE(k, a) dev_pre((k), (a))
#define POST(k, a, w, d) do { obs_record((k), (a), (w), (d)); dev_post((k), (a), (d)); } while (0)
#else
#define PRE(k, a) ((void)0)
#define POST(k, a, w, d) ((void)0)
#endif
static inline uint32_t mmio_read32(uintptr_t a) { PRE(0, a); uint32_t v = *(volatile const uint32_t *)a; POST(0, a, 32, v); return v; }
static inline void mmio_write32(uintptr_t a, uint32_t v) { PRE(1, a); *(volatile uint32_t *)a = v; POST(1, a, 32, v); }
static inline void mmio_write8(uintptr_t a, uint8_t v) { PRE(1, a); *(volatile uint8_t *)a = v; POST(1, a, 8, v); }
#endif
