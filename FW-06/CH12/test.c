#include "../CH10/observer.h"
#include "../CH12/uart.h"
static volatile uint32_t st, tx;
static unsigned reads, ready_at, accepted, illegal;
static uint32_t last;
void dev_pre(int k, uintptr_t a) { if (!k && a == (uintptr_t)&st) { reads++; st = (ready_at && reads >= ready_at) ? 1u : 0u; } }
void dev_post(int k, uintptr_t a, uint32_t d) { if (k && a == (uintptr_t)&tx) { if (st & 1u) { accepted++; last = d; } else illegal++; } }
static void run(const char *name, unsigned at, unsigned budget) {
    uart_t u = { (uintptr_t)&st, (uintptr_t)&tx, 1u, 1u, 1 };
    ev_t p[32]; unsigned n = 0;
    int want = (at && at <= budget) ? UART_OK : UART_ERR_TIMEOUT;
    unsigned polls = want == UART_OK ? at : budget;
    for (unsigned i = 1; i <= polls; i++) p[n++] = R32(&st, (at && i >= at) ? 1u : 0u);
    if (want == UART_OK) p[n++] = W32(&tx, 0x41u);
    reads = accepted = illegal = 0; ready_at = at; st = 0; last = 0; nev = 0;
    int rc = uart_putc_polling(&u, 0x41u, budget);
    int k = first_div(p, n); dump(name);
    result(name, rc == want && k < 0 && illegal == 0, k, want == UART_OK ? last == 0x41u : rc == want);
    if (at == 1) {   /* test-side MODEL transmitter: 8N1 frame of the byte the device accepted */
        out_s("FRAME "); out_c('0'); for (int i = 0; i < 8; i++) out_c((char)('0' + (last >> i & 1u))); out_c('1'); out_c('\n');
    }
}
int main(void) {
    run("c12_ready1", 1, 5);
    run("c12_ready3", 3, 5);
    run("c12_lastpoll", 5, 5);
    run("c12_never", 0, 5);
    uart_t bad = { 0, 0, 0, 0, 0 }; nev = 0;
    int rc = uart_putc_polling(&bad, 0x41u, 5);
    result("c12_badcontract", rc == UART_ERR_CONTRACT && nev == 0, -1, rc == UART_ERR_CONTRACT);
    return 0;
}
