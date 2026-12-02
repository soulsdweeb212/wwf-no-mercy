#include "common.h"

typedef struct Chan {
    char pad0[0xCE];
    s8 unkCE;
} Chan;

u8 *func_8002A208(Chan *chan, u8 *p) {
    chan->unkCE = 0;
    return p;
}
