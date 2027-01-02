#include "act.h"
static void add(job_rec_t *log, unsigned *n, unsigned cap, char who, uint32_t r, uint32_t s, uint32_t f) {
    if (*n < cap) { log[*n] = (job_rec_t){ who, r, s, f }; (*n)++; }
}
void coop_run(sys_t *s, uint32_t horizon, job_rec_t *log, unsigned *n, unsigned cap) {
    uint32_t now = 0, next_acq = 0, seq = 0, c;
    static const uint32_t diag_at[2] = { 25u, 73u };
    unsigned nd = 0;
    uint32_t diag_rel = 0;
    *n = 0;
    while (now < horizon) {
        while (nd < 2u && now >= diag_at[nd]) { s->diag_raised++; diag_rel = diag_at[nd++]; }
        if (now >= next_acq) { c = acq_step(s, seq++); add(log, n, cap, 'A', next_acq, now, now + c); now += c; next_acq += ACQ_PERIOD; continue; }
        c = diag_step(s);
        if (c) { add(log, n, cap, 'D', diag_rel, now, now + c); now += c; continue; }
        uint32_t t0 = now;
        c = tel_step(s, now);
        if (c) { add(log, n, cap, 'T', t0, t0, t0 + c); now += c; } else now++;
    }
}
