#include "../CH10/observer.h"
#include "../CH13/tsend.h"
static volatile uint32_t st, tx, cnt, lo, hi;
static uint32_t tick;
static uint64_t wide;
static unsigned reads, ready_at;
void dev_pre(int k, uintptr_t a) {
    if (k) return;
    if (a == (uintptr_t)&cnt) cnt = tick;
    if (a == (uintptr_t)&st) { reads++; st = (ready_at && reads >= ready_at) ? 1u : 0u; }
    if (a == (uintptr_t)&lo) lo = (uint32_t)wide;
    if (a == (uintptr_t)&hi) hi = (uint32_t)(wide >> 32);
}
void dev_post(int k, uintptr_t a, uint32_t d) {
    (void)d;
    if (!k && a == (uintptr_t)&st) tick += 10u;
    if (!k && (a == (uintptr_t)&lo || a == (uintptr_t)&hi)) wide++;
}
static void run(const char *name, uint32_t t0, unsigned at) {
    const uint32_t timeout = 30u;
    uart_t u = { (uintptr_t)&st, (uintptr_t)&tx, 1u, 1u, 1 };
    ev_t p[32]; unsigned n = 0, i;
    int want = UART_ERR_TIMEOUT;
    p[n++] = R32(&cnt, t0);
    for (i = 1; i <= 8; i++) {
        uint32_t el = 10u * (i - 1u), r = (at && i >= at) ? 1u : 0u;
        p[n++] = R32(&cnt, t0 + el); p[n++] = R32(&st, r);
        if (el >= timeout) break;
        if (r) { want = UART_OK; p[n++] = W32(&tx, 0x41u); break; }
    }
    tick = t0; reads = 0; ready_at = at; nev = 0;
    int rc = uart_send_timed(&u, (uintptr_t)&cnt, 0x41u, timeout, 16u);
    int k = first_div(p, n); dump(name);
    result(name, rc == want && k < 0, k, rc == want);
}
int main(void) {
    run("c13_immediate", 100u, 1);
    run("c13_before", 100u, 3);
    run("c13_never", 100u, 0);
    run("c13_boundary", 100u, 4);
    run("c13_rollover_ok", 0xFFFFFFF0u, 3);
    run("c13_rollover_to", 0xFFFFFFF0u, 0);
    result("c13_wrap_vectors", tb_elapsed(250, 7, 8) == 13u && tb_elapsed(1000, 1100, 16) == 100u && tb_elapsed(65486, 50, 16) == 100u, -1, 1);
    wide = 0xFFFFFFFFull; nev = 0;
    uint64_t before = wide, v = tb_read64((uintptr_t)&lo, (uintptr_t)&hi), after = wide;
    dump("tear");
    out_s("SAMPLE hi="); out_x((uint32_t)(v >> 32)); out_s(" lo="); out_x((uint32_t)v); out_c('\n');
    result("c13_coherent", v >= before && v <= after, (v >= before && v <= after) ? -1 : 1, 1);
    return 0;
}
