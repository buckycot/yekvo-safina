#include "irq.h"
/* MODEL event source. No CSR, vector or interrupt number is assumed. */
void irq_raise(irq_src_t *s) { s->E = 1u; s->P = 1u; }
static void irq_service(irq_src_t *s) {
#ifndef FAULT_NO_COMPLETE
    s->E = 0u; s->P = 0u; s->A++;
#else
    (void)s;
#endif
}
void irq_dispatch(irq_src_t *s) {
    if (!s->P) return;          /* level sensitive: eligible while pending */
    s->H++;
    irq_on_entry(s);
    irq_service(s);
}
