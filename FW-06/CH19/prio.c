#include "sched.h"
typedef struct { uint32_t release, start, left; int active; } tcb_t;
unsigned prio_tcb_bytes(void) { return 3u * sizeof(tcb_t); }
/* preemptive fixed priority, one MODEL time unit per loop. Index: 0 acquisition, 1 diagnostics, 2 telemetry.
   A step's effect is applied when the job is dispatched; its cost is then consumed and can be preempted. */
void prio_run(sys_t *s, uint32_t horizon, job_rec_t *log, unsigned *n, unsigned cap, uint32_t *switches) {
#ifdef FAULT_BAD_PRIO
    static const int order[3] = { 2, 0, 1 };     /* telemetry above acquisition */
#else
    static const int order[3] = { 0, 1, 2 };
#endif
    static const char who[3] = { 'A', 'D', 'T' };
    static const uint32_t diag_at[2] = { 25u, 73u };
    tcb_t t[3] = {0};
    uint32_t seq = 0, diag_rel = 0; unsigned nd = 0; int last = -1;
    *n = 0; *switches = 0;
    for (uint32_t now = 0; now < horizon; now++) {
        while (nd < 2u && now >= diag_at[nd]) { s->diag_raised++; diag_rel = diag_at[nd++]; }
        for (int o = 0; o < 3; o++) {
            int i = order[o];
            if (!t[i].active) {
                uint32_t c = 0, rel = now;
                if (i == 0 && now >= seq * ACQ_PERIOD) { rel = seq * ACQ_PERIOD; c = acq_step(s, seq++); }
                if (i == 1) { c = diag_step(s); rel = diag_rel; }
                if (i == 2) c = tel_step(s, now);
                if (!c) continue;
                t[i] = (tcb_t){ rel, now, c, 1 };
            }
            if (last != i) { (*switches)++; last = i; }
            if (--t[i].left == 0u) {
                if (*n < cap) { log[*n] = (job_rec_t){ who[i], t[i].release, t[i].start, now + 1u }; (*n)++; }
                t[i].active = 0;
            }
            break;
        }
    }
}
