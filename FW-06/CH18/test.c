#include "../CH18/report.h"
static sys_t s;
static void run(uint32_t delay, uint32_t horizon) {
    s = (sys_t){0}; s.ready_delay = delay;
    coop_run(&s, horizon, jl, &nj, 200u);
}
int main(void) {
    run(6u, 200u); jobs("nominal", 16); account("nominal", &s);
    int k = first_late();
    result("c18_nominal", k < 0 && q_conserved(&s.q) && s.q.dropped == 0u, k, s.q.consumed > 0u);
    result("c18_diag", s.diag_handled == 2u, -1, s.diag_handled > 0u);
    run(35u, 400u); account("pressure", &s);
    result("c18_pressure", q_conserved(&s.q) && s.q.hwm == QCAP && s.q.dropped > 0u, s.first_bad ? (int)s.first_bad - 1 : -1, s.q.consumed > 0u);
    run(120u, 300u); jobs("slow", 8); account("slow_device", &s);
    k = first_late();
    result("c18_slow_device", k < 0 && q_conserved(&s.q), k >= 0 ? k : (s.first_bad ? (int)s.first_bad - 1 : -1), s.q.produced > 0u);
    run(0xFFFFFFFFu, 200u); jobs("missing", 12); account("missing_event", &s);
    result("c18_missing_event", s.timeouts > 0u && q_conserved(&s.q) && first_late() < 0, s.timeouts ? -1 : 0, s.q.produced > 0u);
    return 0;
}
