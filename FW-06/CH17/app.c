#include "app.h"
int app_run(svc_t *s) {
    int st = APP_OPERATING;
#ifdef FAULT_HIDDEN_PLATFORM
    static plat_cfg_t patched;                  /* application "knows" the data register of platform A */
    const plat_cfg_t *saved = s->cfg;
    patched.status = saved->status; patched.ready_mask = saved->ready_mask;
    patched.ready_value = saved->ready_value; patched.data = (uintptr_t)&plat_a_tx; s->cfg = &patched;
#endif
    if (svc_publish(s, 'O') != 0) st = APP_DEGRADED;
#ifdef FAULT_HIDDEN_PLATFORM
    s->cfg = saved;
#endif
    if (svc_publish(s, 'K') != 0) st = APP_DEGRADED;
#ifdef FAULT_CROSS_STATE
    if (st == APP_DEGRADED) s->state = SVC_VALID;   /* application mutates a state it does not own */
#endif
    return st;
}
