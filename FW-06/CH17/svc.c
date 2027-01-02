#include "svc.h"
#include "drv.h"
static void svc_set(svc_t *s, int st) { s->state = st; if (s->nlog < 16u) s->log[s->nlog++] = st; }
void svc_init(svc_t *s, const plat_cfg_t *cfg) { s->cfg = cfg; s->nlog = 0; svc_set(s, SVC_INVALID); }
int svc_publish(svc_t *s, uint8_t byte) {
    for (int attempt = 0; attempt < 2; attempt++)          /* retry policy lives here */
        if (drv_putc(s->cfg, byte, 4u) == DRV_IO_OK) { svc_set(s, SVC_VALID); return 0; }
    svc_set(s, SVC_STALE);
    return -1;
}
