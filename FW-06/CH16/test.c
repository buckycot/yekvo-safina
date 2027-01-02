#include "../CH10/observer.h"
#include "../CH16/ext.h"
typedef struct { char k; uint8_t v; } pe_t;
static pe_t tr[64]; static unsigned nt;
static void rec(char k, uint8_t v) { if (nt < 64) { tr[nt].k = k; tr[nt].v = v; } nt++; }
static int div_at(const pe_t *p, unsigned n) {
    unsigned i;
    for (i = 0; i < n && i < nt; i++) if (p[i].k != tr[i].k || p[i].v != tr[i].v) return (int)i;
    return n == nt ? -1 : (int)i;
}
static void show(const char *tag) {
    out_s(tag); for (unsigned i = 0; i < nt && i < 64; i++) { out_c(' '); out_c(tr[i].k); out_u(tr[i].v); } out_c('\n');
}
static volatile uint32_t cfg, cs, tx, status, rx, dir, outreg;
static unsigned stuck, accepted, mosi, shift;
void dev_pre(int k, uintptr_t a) { (void)k; (void)a; }
static void set_data(unsigned b) { mosi = b; rec('D', (uint8_t)b); }
static void rise(void) { shift = (shift << 1) | mosi; rec('R', (uint8_t)mosi); }   /* device samples here (mode 0) */
void dev_post(int k, uintptr_t a, uint32_t d) {
    if (!k) return;
    if (a == (uintptr_t)&cs) {
        if (d) { rec('L', 0); shift = 0; mosi = 0; status = 0; }
        else { rec('H', 0); if ((shift & 0xFFu) == 0xA5u) accepted++; shift = 0; }
    }
    if (a == (uintptr_t)&tx && !stuck) {           /* controller model generates the waveform */
        for (int i = 7; i >= 0; i--) {
            unsigned b = (d >> i) & 1u;
            if (cfg == 0u) { set_data(b); rise(); rec('F', 0); }
            else { rise(); set_data(b); rec('F', 0); }
        }
        rx = 0x5Au; status = 1u;
    }
}
static unsigned prediction(pe_t *p, uint8_t byte) {
    unsigned n = 0;
    p[n++] = (pe_t){'L', 0};
    for (int i = 7; i >= 0; i--) { uint8_t b = (byte >> i) & 1u; p[n++] = (pe_t){'D', b}; p[n++] = (pe_t){'R', b}; p[n++] = (pe_t){'F', 0}; }
    p[n++] = (pe_t){'H', 0};
    return n;
}
static void spi_case(const char *name, const ext_regs_t *r) {
    pe_t p[32]; unsigned n = prediction(p, 0xA5u); uint8_t got = 0;
    nt = 0; accepted = 0; stuck = 0; status = 0;
    int rc = spi_xfer(r, 0xA5u, &got, 8u);
    int k = div_at(p, n); show(name);
    out_s("DEVICE accepted="); out_u(accepted); out_s(" controller_status="); out_u(status); out_c('\n');
    result(name, rc == EXT_OK && k < 0 && accepted == 1u, k, rc == EXT_OK);
}
/* I2C bus and target model: target address 0x50 */
static int selected, first, busy; static unsigned databytes;
static void b_start(void) { rec('S', 0); first = 1; busy = 1; }
static int b_byte(uint8_t b) {
    rec('B', b);
    int ack;
    if (first) { selected = (b == 0xA0u); first = 0; ack = selected; } else { ack = selected; databytes++; }
    rec('A', (uint8_t)ack);
    return ack;
}
static void b_stop(void) { rec('P', 0); busy = 0; }
static void i2c_case(const char *name, uint8_t addr) {
    static const i2c_if_t bus = { b_start, b_byte, b_stop };
    static const uint8_t d[2] = { 0x10u, 0x22u };
    pe_t p[16]; unsigned n = 0; int ok = (addr == 0x50u);
    p[n++] = (pe_t){'S', 0}; p[n++] = (pe_t){'B', (uint8_t)(addr << 1)}; p[n++] = (pe_t){'A', (uint8_t)ok};
    if (ok) for (int i = 0; i < 2; i++) { p[n++] = (pe_t){'B', d[i]}; p[n++] = (pe_t){'A', 1}; }
    p[n++] = (pe_t){'P', 0};
    nt = 0; databytes = 0;
    int rc = i2c_write(&bus, addr, d, 2);
    int k = div_at(p, n); show(name);
    unsigned bytes = 0; for (unsigned i = 0; i < nt; i++) if (tr[i].k == 'B') bytes++;
    out_s("I2C serialized_bits="); out_u(2u + 9u * bytes); out_s(" data_bytes="); out_u(databytes); out_c('\n');
    result(name, k < 0 && rc == (ok ? EXT_OK : EXT_NACK) && !busy, k, !busy);
}
int main(void) {
    ext_regs_t r = { (uintptr_t)&cfg, (uintptr_t)&cs, (uintptr_t)&tx, (uintptr_t)&status, (uintptr_t)&rx, (uintptr_t)&dir, (uintptr_t)&outreg };
    spi_case("c16_spi", &r);
    uint8_t got = 0; nt = 0; stuck = 1; status = 0; accepted = 0;
    int rc = spi_xfer(&r, 0xA5u, &got, 8u);
    show("c16_timeout_trace");
    result("c16_spi_timeout", rc == EXT_TIMEOUT && cs == 0u && accepted == 0u, -1, rc == EXT_TIMEOUT);
    spi_case("c16_spi_after_timeout", &r);
    dir = 0; outreg = 0; gpio_drive(&r, 1u);
    unsigned pin = dir ? outreg : 2u;          /* 2 = not driven */
    out_s("GPIO out="); out_u(outreg); out_s(" dir="); out_u(dir); out_s(" pin="); out_u(pin); out_c('\n');
    result("c16_gpio", pin == 1u, pin == 1u ? -1 : 0, outreg == 1u);
    i2c_case("c16_i2c_ack", 0x50u);
    i2c_case("c16_i2c_nack", 0x51u);
    i2c_case("c16_i2c_after_nack", 0x50u);
    return 0;
}
