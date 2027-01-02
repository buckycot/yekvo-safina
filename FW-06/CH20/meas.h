#include "../CH13/tsend.h"
#include "../CH18/act.h"
enum { OP_PENDING, OP_SUCCESS, OP_TIMEOUT };
typedef struct { int state; unsigned transitions; } op_t;
void op_complete(op_t *o);
void op_expire(op_t *o);
void meas_report(queue_t *q, const uart_t *u, uintptr_t counter, op_t *o);
