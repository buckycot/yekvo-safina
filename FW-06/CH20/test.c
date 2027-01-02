#include "../CH10/observer.h"
#include "../CH20/meas.h"
static volatile uint32_t st, tx, cnt;
static uint32_t tick, sent, sum;
static int dead;
void dev_pre(int k, uintptr_t a) {
    if (!k && a == (uintptr_t)&cnt) cnt = tick;
    if (!k && a == (uintptr_t)&st) st = dead ? 0u : 1u;
}
void dev_post(int k, uintptr_t a, uint32_t d) {
    if (!k && a == (uintptr_t)&st) tick += 10u;
    if (k && a == (uintptr_t)&tx) { sent++; sum += d; }
}
int main(void) {
    static queue_t q;
    uart_t u = { (uintptr_t)&st, (uintptr_t)&tx, 1u, 1u, 1 };
    op_t o = { 0, 0 };
    for (uint32_t i = 1; i <= 3; i++) q_push(&q, i);
    for (int i = 0; i < 3; i++) meas_report(&q, &u, (uintptr_t)&cnt, &o);
    result("c20_demo_normal", o.state == OP_SUCCESS && sent == 3u && sum == 6u, -1, o.state == OP_SUCCESS);
    dead = 1; q_push(&q, 4u); meas_report(&q, &u, (uintptr_t)&cnt, &o);
    out_s("OP after expiry state="); out_u((uint32_t)o.state); out_s(" transitions="); out_u(o.transitions); out_c('\n');
    op_complete(&o);                           /* late completion event */
    out_s("OP after late completion state="); out_u((uint32_t)o.state); out_s(" transitions="); out_u(o.transitions); out_c('\n');
    result("c20_terminal", o.state == OP_TIMEOUT && o.transitions == 1u, o.transitions == 1u ? -1 : 1, o.state != OP_PENDING);
    dead = 0; q_push(&q, 5u); meas_report(&q, &u, (uintptr_t)&cnt, &o);
    result("c20_recovery", o.state == OP_SUCCESS && sent == 4u, -1, o.state == OP_SUCCESS);
    out_s("CLAIM Np="); out_u(q.produced); out_s(" Nc="); out_u(q.consumed); out_s(" Nq="); out_u(q.count); out_s(" Nd="); out_u(q.dropped); out_c('\n');
    result("c20_conservation", q_conserved(&q) && q.consumed == sent, -1, q.consumed > 0u);
    return 0;
}
