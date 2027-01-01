#include "../CH10/observer.h"
#include "../CH15/drv.h"
static volatile uint32_t ctrl, status, cnt;
static uint32_t tick, old_ctrl, latched_mode;
static unsigned reads, ready_at;
void dev_pre(int k, uintptr_t a) {
    if (k && a == (uintptr_t)&ctrl) old_ctrl = ctrl;
    if (!k && a == (uintptr_t)&cnt) cnt = tick;
    if (!k && a == (uintptr_t)&status) { reads++; status = (ready_at && reads >= ready_at && latched_mode) ? 1u : 0u; }
}
void dev_post(int k, uintptr_t a, uint32_t d) {
    if (k && a == (uintptr_t)&ctrl) {
        uint32_t ev_bit = old_ctrl & EVENT_W1C;
        if (d & EVENT_W1C) ev_bit = 0;
        if (!(old_ctrl & CTRL_EN) && (d & CTRL_EN)) latched_mode = (d & MODE_MASK) >> MODE_SHIFT;   /* MODE latched on enable */
        ctrl = (d & ~EVENT_W1C) | ev_bit;
    }
    if (!k && a == (uintptr_t)&status) tick += 10u;
}
static void setup(unsigned at) { ctrl = EVENT_W1C; status = 0; tick = 1000u; reads = 0; ready_at = at; latched_mode = 0; nev = 0; }
static unsigned writes(void) { unsigned w = 0; for (unsigned i = 0; i < nev; i++) w += ev[i].kind; return w; }
int main(void) {
    drv_t d = { (uintptr_t)&ctrl, (uintptr_t)&status, (uintptr_t)&cnt, 1, DRV_UNINIT };
    setup(2);
    int rc = drv_init(&d, 5u, 26u, 100u, 16u);
    ev_t p[] = { R32(&ctrl, EVENT_W1C), W32(&ctrl, 0x1A50u), W32(&ctrl, 0x1A51u), R32(&cnt, 1000u),
                 R32(&status, 0u), R32(&cnt, 1010u), R32(&status, 1u), R32(&cnt, 1020u) };
    int k = first_div(p, 8); dump("init");
    int cfg_ok = rc == DRV_OK && (ctrl & (MODE_MASK | DIV_MASK | CTRL_EN)) == 0x1A51u;
    result("c15_init", cfg_ok && k < 0 && (ctrl & EVENT_W1C), k, cfg_ok);
    int had = 0; drv_take_event(&d, &had);
    result("c15_event", had && ctrl == 0x1A51u, -1, had);
    drv_reset(&d); setup(0);
    rc = drv_init(&d, 5u, 26u, 30u, 16u);
    unsigned w1 = writes();
    result("c15_stuck", rc == DRV_TIMEOUT && d.state == DRV_ERROR && w1 == 2u, -1, rc == DRV_TIMEOUT);
    ready_at = 1; nev = 0;
    rc = drv_init(&d, 5u, 26u, 30u, 16u);
    result("c15_error_sticky", rc == DRV_BAD_STATE && d.state == DRV_ERROR && nev == 0, -1, rc == DRV_BAD_STATE);
    drv_reset(&d); setup(3);                 /* ready exactly at elapsed == timeout */
    rc = drv_init(&d, 5u, 26u, 30u, 16u);
    result("c15_boundary", rc == DRV_TIMEOUT, -1, rc == DRV_TIMEOUT);
    drv_reset(&d); setup(1);
    rc = drv_init(&d, 5u, 26u, 100u, 16u);
    result("c15_recovery", rc == DRV_OK && d.state == DRV_READY, -1, rc == DRV_OK);
    drv_reset(&d); setup(1);
    int a = drv_init(&d, 6u, 26u, 100u, 16u), b = drv_init(&d, 5u, 0u, 100u, 16u);
    result("c15_illegal", a == DRV_BAD_ARG && b == DRV_BAD_ARG && nev == 0, -1, a == DRV_BAD_ARG);
    out_s("MASKS EN="); out_x(CTRL_EN); out_s(" MODE="); out_x(MODE_MASK); out_s(" DIV="); out_x(DIV_MASK); out_s(" EVENT="); out_x(EVENT_W1C); out_c('\n');
    uint32_t v = 0; drv_encode(5u, 26u, &v); out_s("ENCODE 5,26="); out_x(v); out_c('\n');
    return 0;
}
