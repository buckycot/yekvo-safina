#include <stddef.h>
#include "act.h"
void *memset(void *d, int c, size_t n) { unsigned char *p = d; while (n--) *p++ = (unsigned char)c; return d; }   /* no libc in this image */
void q_push(queue_t *q, uint32_t v) {
    q->produced++;
#ifdef FAULT_BOOL_FLAG
    q->q[q->head] = v; q->count = 1u; if (q->hwm < 1u) q->hwm = 1u;   /* a flag: later events overwrite */
#else
    if (q->count == QCAP) { q->dropped++; return; }                   /* policy: reject newest, count it */
    q->q[(q->head + q->count) % QCAP] = v; q->count++;
    if (q->count > q->hwm) q->hwm = q->count;
#endif
}
int q_peek(const queue_t *q, uint32_t *v) { if (!q->count) return 0; *v = q->q[q->head]; return 1; }
void q_pop_consumed(queue_t *q) { if (q->count) { q->head = (q->head + 1u) % QCAP; q->count--; q->consumed++; } }
void q_drop_front(queue_t *q) { if (q->count) { q->head = (q->head + 1u) % QCAP; q->count--; q->dropped++; } }
int q_conserved(const queue_t *q) { return q->produced == q->consumed + q->count + q->dropped; }
uint32_t acq_step(sys_t *s, uint32_t seq) {
    q_push(&s->q, seq);
    if (!s->first_bad && !q_conserved(&s->q)) s->first_bad = seq + 1u;
    return 1u;
}
static void tel_done(sys_t *s) { q_pop_consumed(&s->q); s->tel_state = TEL_IDLE; }
uint32_t tel_step(sys_t *s, uint32_t now) {
    uint32_t v;
    if (s->tel_state == TEL_IDLE) {
        if (!q_peek(&s->q, &v)) return 0u;
        s->starts++;
#ifdef FAULT_BLOCKING
        uint32_t wait = s->ready_delay < 1000u ? s->ready_delay : 1000u;
        tel_done(s);
        return 2u + wait;                       /* busy-waits for the device */
#else
        s->tel_state = TEL_WAITING; s->tel_start = now;
        s->ready_at = s->ready_delay == 0xFFFFFFFFu ? 0xFFFFFFFFu : now + s->ready_delay;
        return (s->burst_cost && s->starts % 3u == 0u) ? s->burst_cost : 2u;
#endif
    }
    if (now >= s->ready_at) { tel_done(s); return 1u; }
#ifndef FAULT_NO_TIMEOUT
    if (now - s->tel_start >= TEL_TIMEOUT) { q_drop_front(&s->q); s->timeouts++; s->tel_state = TEL_IDLE; return 1u; }
#endif
    return 0u;                                  /* not eligible: give the CPU back */
}
uint32_t diag_step(sys_t *s) { if (s->diag_handled >= s->diag_raised) return 0u; s->diag_handled++; return 1u; }
