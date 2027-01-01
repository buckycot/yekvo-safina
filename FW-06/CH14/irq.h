#include <stdint.h>
typedef struct { volatile uint32_t E, P, H, A; } irq_src_t;
void irq_raise(irq_src_t *s);
void irq_dispatch(irq_src_t *s);
void irq_on_entry(const irq_src_t *s);   /* observation point supplied by the test */
