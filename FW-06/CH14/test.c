#include "../CH10/common.h"
#include "../CH14/irq.h"
static irq_src_t src;
typedef struct { uint32_t E, P, H, A; } snap_t;
static snap_t tr[8]; static unsigned n;
static void snap(void) { if (n < 8) { tr[n].E = src.E; tr[n].P = src.P; tr[n].H = src.H; tr[n].A = src.A; n++; } }
static int watch_entry;
void irq_on_entry(const irq_src_t *s) { (void)s; if (watch_entry) { watch_entry = 0; snap(); } }
static volatile uint32_t shared, isr_count, fg_count;
int main(void) {
    static const snap_t p[4] = { {0,0,0,0}, {1,1,0,0}, {1,1,1,0}, {0,0,1,1} };
    snap(); irq_raise(&src); snap();
    watch_entry = 1; irq_dispatch(&src); snap();   /* row 3 is captured at entry, row 4 after service */
    int k = -1;
    for (unsigned i = 0; i < 4; i++) if (tr[i].E != p[i].E || tr[i].P != p[i].P || tr[i].H != p[i].H || tr[i].A != p[i].A) { k = (int)i; break; }
    for (unsigned i = 0; i < n; i++) { out_s("trace "); out_u(tr[i].E); out_c(','); out_u(tr[i].P); out_c(','); out_u(tr[i].H); out_c(','); out_u(tr[i].A); out_c('\n'); }
    for (int i = 0; i < 4; i++) irq_dispatch(&src);   /* next legal opportunities */
    out_s("after 5 opportunities H="); out_u(src.H); out_s(" A="); out_u(src.A); out_c('\n');
    result("c14_lifecycle", k < 0 && src.H == 1u && src.A == 1u, k, src.H >= 1u);
    /* foreground progress with an event in the middle */
    src.E = src.P = src.H = src.A = 0;
    uint32_t sum = 0;
    for (uint32_t i = 0; i < 100u; i++) { if (i == 37u) irq_raise(&src); sum += i; irq_dispatch(&src); }
    result("c14_foreground", sum == 4950u && src.H == 1u && src.A == 1u, -1, sum == 4950u);
    /* lost update: the event lands between load and store of a shared counter */
    shared = 0; uint32_t t = shared; shared = shared + 1u; shared = t + 1u;
    isr_count = 0; fg_count = 0; isr_count++; fg_count++;
    out_s("shared_counter="); out_u(shared); out_s(" single_writer_total="); out_u(isr_count + fg_count); out_c('\n');
    result("c14_shared", shared == 1u && isr_count + fg_count == 2u, -1, 1);
    /* latency in MODEL ticks: foreground offers an opportunity every 7 ticks, service takes 3 */
    for (uint32_t i = 0; i < 12u; i++) {
        uint32_t raise = 5u + 13u * i, now = raise, entry_t;
        src.E = src.P = src.H = src.A = 0; irq_raise(&src);
        while (now % 7u) now++;
        entry_t = now; irq_dispatch(&src);
        out_s("LAT "); out_u(raise); out_c(' '); out_u(entry_t - raise); out_c(' '); out_u(entry_t + 3u - raise); out_c('\n');
    }
    return 0;
}
