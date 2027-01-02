#ifndef ACT_H
#define ACT_H
#include <stdint.h>
#define QCAP 4u
#define ACQ_PERIOD 10u
#define ACQ_DEADLINE 10u
#define TEL_TIMEOUT 40u
typedef struct { uint32_t q[QCAP]; unsigned head, count, hwm, produced, consumed, dropped; } queue_t;
enum { TEL_IDLE, TEL_WAITING };
typedef struct {
    queue_t q; int tel_state; uint32_t tel_start, ready_at, ready_delay, burst_cost;
    unsigned starts, timeouts, diag_raised, diag_handled, first_bad;
} sys_t;
typedef struct { char who; uint32_t release, start, finish; } job_rec_t;
void q_push(queue_t *q, uint32_t v);
int q_peek(const queue_t *q, uint32_t *v);
void q_pop_consumed(queue_t *q);
void q_drop_front(queue_t *q);
int q_conserved(const queue_t *q);
uint32_t acq_step(sys_t *s, uint32_t seq);      /* each step returns its cost in MODEL time units */
uint32_t tel_step(sys_t *s, uint32_t now);
uint32_t diag_step(sys_t *s);
void coop_run(sys_t *s, uint32_t horizon, job_rec_t *log, unsigned *n, unsigned cap);
#endif
