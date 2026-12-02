#include "common.h"

typedef struct Chan {
    char pad0[0xCA];
    u8 unkCA;
} Chan;

u8 *func_8002A334(Chan *chan, u8 *p) {
    chan->unkCA = *p;
    return p + 1;
}
