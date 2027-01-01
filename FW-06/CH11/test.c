#include "../CH10/observer.h"
#include "../CH11/reg.h"
static volatile uint32_t bank[5];   /* DEMO, NEIGHBOR, ID(ro), CTRL(wo), THRESH */
void dev_pre(int k, uintptr_t a) { (void)k; (void)a; }
void dev_post(int k, uintptr_t a, uint32_t d) { (void)k; (void)a; (void)d; }
int main(void) {
    const uint32_t V = 0xA5A55A5Au;
    reg_t demo = { (uintptr_t)&bank[0], ACC_R | ACC_W, 0xFFFFFFFFu };
    reg_t id = { (uintptr_t)&bank[2], ACC_R, 0 };
    reg_t ctrl = { (uintptr_t)&bank[3], ACC_W, 0xFFFFFFFFu };
    reg_t thr = { (uintptr_t)&bank[4], ACC_R | ACC_W, 1023u };
    uint32_t got = 0;
    bank[1] = V;                      /* neighbour holds the same value on purpose */
    nev = 0; reg_write(&demo, V); reg_read(&demo, &got);
    ev_t p[] = { W32(&bank[0], V), R32(&bank[0], V) };
    int k = first_div(p, 2); dump("demo");
    result("c11_demo", k < 0, k, got == V);
    bank[2] = 0x1D000001u; nev = 0;
    int w = reg_write(&id, 5u); reg_read(&id, &got);
    ev_t pi[] = { R32(&bank[2], 0x1D000001u) };
#ifndef FAULT_NEIGHBOR
    k = first_div(pi, 1);
    result("c11_readonly", w < 0 && k < 0, k, bank[2] == 0x1D000001u);
    nev = 0; reg_write(&ctrl, 3u); int r = reg_read(&ctrl, &got);
    ev_t pc[] = { W32(&bank[3], 3u) };
    k = first_div(pc, 1);
    result("c11_writeonly", r < 0 && k < 0, k, bank[3] == 3u);
#else
    (void)w; (void)pi;
#endif
    nev = 0; int a = reg_write(&thr, 1023u), b = reg_write(&thr, 1024u);
    ev_t pt[] = { W32(&bank[4], 1023u) };
    k = first_div(pt, 1); dump("thresh");
    result("c11_transfer", a == 0 && b == -2 && k < 0, k, a == 0);
    return 0;
}
