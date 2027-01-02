#include "../CH10/observer.h"
#include "../CH17/app.h"
int before_run(void);
void dev_pre(int k, uintptr_t a) { (void)k; (void)a; }
void dev_post(int k, uintptr_t a, uint32_t d) { (void)k; (void)a; (void)d; }
static unsigned predict(ev_t *p, const plat_cfg_t *c, uint32_t idle) {
    unsigned n = 0;
    p[n++] = R32(c->status, idle); p[n++] = W32(c->data, 'O');
    p[n++] = R32(c->status, idle); p[n++] = W32(c->data, 'K');
    return n;
}
int main(void) {
    ev_t p[8]; unsigned n; svc_t s;
    plat_a_status = 1u; plat_b_status = 0u;          /* both ready in their own polarity */
    n = predict(p, &bsp_a, 1u);
    nev = 0; int b = before_run(); int k = first_div(p, n); dump("before_A");
    result("c17_before_A", b == APP_OPERATING && k < 0, k, b == APP_OPERATING);
    svc_init(&s, &bsp_a); nev = 0; int a = app_run(&s); k = first_div(p, n); dump("after_A");
    result("c17_after_A", a == APP_OPERATING && k < 0, k, a == APP_OPERATING);
    n = predict(p, &bsp_b, 0u);
    svc_init(&s, &bsp_b); nev = 0; a = app_run(&s); k = first_div(p, n); dump("after_B");
    result("c17_after_B", a == APP_OPERATING && k < 0, k, a == APP_OPERATING);
    plat_a_status = 0u; svc_init(&s, &bsp_a); nev = 0; a = app_run(&s);
    int owned = s.nlog > 0u && s.log[s.nlog - 1u] == s.state;
    out_s("STATE log="); for (unsigned i = 0; i < s.nlog; i++) { out_u((uint32_t)s.log[i]); out_c(' '); }
    out_s("actual="); out_u((uint32_t)s.state); out_s(" app="); out_u((uint32_t)a); out_c('\n');
    result("c17_state_owner", a == APP_DEGRADED && owned && s.state == SVC_STALE, owned ? -1 : (int)s.nlog, a == APP_DEGRADED);
    return 0;
}
