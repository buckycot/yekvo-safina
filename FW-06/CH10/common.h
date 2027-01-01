#include <stdint.h>
#include <stddef.h>
/* QEMU virt UART: used only to print results in this MODEL */
static inline void out_c(char c) { *(volatile uint8_t *)0x10000000u = (uint8_t)c; }
static inline void out_s(const char *s) { while (*s) out_c(*s++); }
static inline void out_u(uint32_t v) { char b[11]; int i = 0; do { b[i++] = (char)('0' + v % 10u); v /= 10u; } while (v); while (i) out_c(b[--i]); }
static inline void out_x(uint32_t v) { out_s("0x"); for (int i = 28; i >= 0; i -= 4) out_c("0123456789ABCDEF"[(v >> i) & 15u]); }
static inline void result(const char *name, int strong_ok, int k, int weak_ok) {
    out_s("RESULT "); out_s(name); out_s(strong_ok ? " strong=PASS" : " strong=FAIL");
    out_s(" k="); if (k < 0) out_c('-'); else out_u((uint32_t)k);
    out_s(weak_ok ? " weak=PASS\n" : " weak=FAIL\n");
}
