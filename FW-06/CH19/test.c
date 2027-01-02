#include "../CH18/report.h"
#include "../CH19/sched.h"
static sys_t s;
int main(void) {
    tick_t tr[NTICK]; uint32_t fin[3] = {0}, sw = 0;
    static const char pred[] = "LLLLHHMMMMMM";
    inv_run(tr, fin);
    int k = -1;
    for (unsigned i = 0; i < NTICK; i++) {
        if (tr[i].run != pred[i] && k < 0) k = (int)i;
        out_s("TICK "); out_u(i); out_s(" run="); out_c(tr[i].run); out_s(" owner="); out_c(tr[i].owner);
        out_s(" ready="); out_u(tr[i].ready); out_s(" blocked="); out_u(tr[i].blocked); out_c('\n');
    }
    uint32_t rh = fin[1] - 1u;
    out_s("HIGH release=1 finish="); out_u(fin[1]); out_s(" R="); out_u(rh); out_s(" D=8\n");
    result("c19_inversion", k < 0 && rh <= 8u, k, fin[0] && fin[1] && fin[2]);
    /* component check: identical under both policies */
    s = (sys_t){0}; acq_step(&s, 0u);
    result("c19_component_acq", s.q.count == 1u && q_conserved(&s.q), -1, 1);
    /* same services, same workload with a 25 unit telemetry burst */
    s = (sys_t){0}; s.ready_delay = 6u; s.burst_cost = 25u;
    coop_run(&s, 300u, jl, &nj, 200u); jobs("coop", 12); account("coop_burst", &s);
    int kc = first_late();
    result("c19_coop_burst_shows_miss", kc >= 0 && q_conserved(&s.q), kc, s.q.consumed > 0u);
    s = (sys_t){0}; s.ready_delay = 6u; s.burst_cost = 25u;
    prio_run(&s, 300u, jl, &nj, 200u, &sw); jobs("prio", 12); account("prio_burst", &s);
    k = first_late();
    result("c19_prio_burst", k < 0 && q_conserved(&s.q), k, s.q.consumed > 0u);
    out_s("OVERHEAD switches="); out_u(sw); out_s(" tcb_bytes="); out_u(prio_tcb_bytes()); out_c('\n');
    s = (sys_t){0}; s.ready_delay = 35u;
    prio_run(&s, 400u, jl, &nj, 200u, &sw); account("prio_pressure", &s);
    result("c19_prio_pressure", q_conserved(&s.q) && s.q.hwm == QCAP && s.q.dropped > 0u, -1, s.q.consumed > 0u);
    return 0;
}
