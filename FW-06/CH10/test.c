#include "../CH10/observer.h"
#include "../CH10/mc.h"
static volatile uint32_t status_reg, command_reg;
void dev_pre(int k, uintptr_t a) { (void)k; (void)a; }
void dev_post(int k, uintptr_t a, uint32_t d) { (void)k; (void)a; (void)d; }
int main(void) {
    mc_regs_t r = { (uintptr_t)&status_reg, (uintptr_t)&command_reg };
    uint32_t got = 0;
    status_reg = 0xCAFE0001u; nev = 0;
    mc_read_status(&r, &got);
    ev_t pr[] = { R32(&status_reg, 0xCAFE0001u) };
    int k = first_div(pr, 1); dump("read");
    result("c10_read", k < 0 && got == 0xCAFE0001u, k, got == 0xCAFE0001u);
    command_reg = 0; nev = 0;
    mc_send(&r, 0xA5u);
    ev_t pw[] = { W32(&command_reg, 0xA5u) };
    k = first_div(pw, 1); dump("write");
    result("c10_write", k < 0, k, command_reg == 0xA5u);
    mc_regs_t bad = { (uintptr_t)&status_reg + 2u, (uintptr_t)&command_reg + 2u };
    nev = 0;
    int a = mc_read_status(&bad, &got), b = mc_send(&bad, 1u);
    result("c10_misaligned", a < 0 && b < 0 && nev == 0, -1, a < 0);
    return 0;
}
