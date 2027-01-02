#include "sched.h"
typedef struct { char name; int prio; uint32_t release, left; int needs_lock; } task_t;
void inv_run(tick_t *tr, uint32_t finish[3]) {
    task_t t[3] = { { 'L', 1, 0, 4, 1 }, { 'H', 3, 1, 2, 1 }, { 'M', 2, 2, 6, 0 } };
    int owner = -1;
    for (uint32_t now = 0; now < NTICK; now++) {
        uint8_t ready = 0, blocked = 0; int pick = -1, best = -1;
        for (int i = 0; i < 3; i++) {
            if (now < t[i].release || !t[i].left) continue;
            if (t[i].needs_lock && owner >= 0 && owner != i) { blocked |= (uint8_t)(1u << i); continue; }
            ready |= (uint8_t)(1u << i);
        }
        for (int i = 0; i < 3; i++) {
            if (!(ready & (1u << i))) continue;
            int p = t[i].prio;
#ifndef FAULT_NO_PI
            if (i == owner) for (int j = 0; j < 3; j++) if ((blocked & (1u << j)) && t[j].prio > p) p = t[j].prio;
#endif
            if (p > best) { best = p; pick = i; }
        }
        if (pick >= 0 && t[pick].needs_lock) owner = pick;
        tr[now].run = pick < 0 ? '-' : t[pick].name; tr[now].owner = owner < 0 ? '-' : t[owner].name;
        tr[now].ready = ready; tr[now].blocked = blocked;
        if (pick >= 0 && --t[pick].left == 0u) { finish[pick] = now + 1u; if (owner == pick) owner = -1; }
    }
}
