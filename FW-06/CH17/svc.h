#include "plat.h"
enum { SVC_INVALID, SVC_VALID, SVC_STALE };
typedef struct { const plat_cfg_t *cfg; int state; int log[16]; unsigned nlog; } svc_t;
void svc_init(svc_t *s, const plat_cfg_t *cfg);
int svc_publish(svc_t *s, uint8_t byte);
