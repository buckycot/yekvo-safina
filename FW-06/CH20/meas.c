#include "meas.h"
static void op_set(op_t *o, int st) { o->state = st; o->transitions++; }
void op_complete(op_t *o) {
#ifndef FAULT_LATE_OVERWRITE
    if (o->state != OP_PENDING) return;       /* terminal state is final */
#endif
    op_set(o, OP_SUCCESS);
}
void op_expire(op_t *o) { if (o->state == OP_PENDING) op_set(o, OP_TIMEOUT); }
void meas_report(queue_t *q, const uart_t *u, uintptr_t counter, op_t *o) {
    uint32_t v;
    if (!q_peek(q, &v)) return;
    o->state = OP_PENDING; o->transitions = 0;
    if (uart_send_timed(u, counter, (uint8_t)v, 30u, 16u) == UART_OK) { op_complete(o); q_pop_consumed(q); }
    else { op_expire(o); q_drop_front(q); }
}
