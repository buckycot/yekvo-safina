#include <stdint.h>
#define CTRL_EN     0x00000001u
#define MODE_MASK   0x00000070u
#define MODE_SHIFT  4
#define DIV_MASK    0x0000FF00u
#define DIV_SHIFT   8
#define EVENT_W1C   0x80000000u
enum { DRV_UNINIT, DRV_CONFIGURING, DRV_READY, DRV_ERROR };
enum { DRV_OK, DRV_BAD_ARG, DRV_OPEN_CONTRACT, DRV_TIMEOUT, DRV_BAD_STATE };
typedef struct { uintptr_t ctrl, status, counter; int valid; int state; } drv_t;
int drv_encode(uint32_t mode, uint32_t div, uint32_t *out);
int drv_init(drv_t *d, uint32_t mode, uint32_t div, uint32_t timeout_ticks, uint32_t max_polls);
int drv_take_event(drv_t *d, int *had_event);
void drv_reset(drv_t *d);
