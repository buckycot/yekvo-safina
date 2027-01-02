#ifndef REPORT_H
#define REPORT_H
#include "../CH10/common.h"
#include "../CH18/act.h"
static job_rec_t jl[200]; static unsigned nj;
/* first acquisition release that breaks its deadline, -1 if none */
static inline int first_late(void) { int a = 0; for (unsigned i = 0; i < nj; i++) if (jl[i].who == 'A') { if (jl[i].finish - jl[i].release > ACQ_DEADLINE) return a; a++; } return -1; }
static inline void account(const char *tag, const sys_t *s) {
    uint32_t rmax = 0; for (unsigned i = 0; i < nj; i++) if (jl[i].who == 'A' && jl[i].finish - jl[i].release > rmax) rmax = jl[i].finish - jl[i].release;
    out_s("ACC "); out_s(tag);
    out_s(" Np="); out_u(s->q.produced); out_s(" Nc="); out_u(s->q.consumed); out_s(" Nq="); out_u(s->q.count);
    out_s(" Nd="); out_u(s->q.dropped); out_s(" hwm="); out_u(s->q.hwm); out_s(" timeouts="); out_u(s->timeouts);
    out_s(" Rmax_acq="); out_u(rmax); out_c('\n');
}
static inline void jobs(const char *tag, unsigned limit) {
    for (unsigned i = 0; i < nj && i < limit; i++) {
        out_s("JOB "); out_s(tag); out_c(' '); out_c(jl[i].who); out_c(' '); out_u(jl[i].release); out_c(' '); out_u(jl[i].start); out_c(' '); out_u(jl[i].finish); out_c('\n');
    }
}
#endif
