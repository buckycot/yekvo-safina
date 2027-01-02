#include "../CH18/act.h"
#define NTICK 12u
typedef struct { char run, owner; uint8_t ready, blocked; } tick_t;   /* bit0 LOW, bit1 HIGH, bit2 MED */
void inv_run(tick_t *t, uint32_t finish[3]);
void prio_run(sys_t *s, uint32_t horizon, job_rec_t *log, unsigned *n, unsigned cap, uint32_t *switches);
unsigned prio_tcb_bytes(void);
