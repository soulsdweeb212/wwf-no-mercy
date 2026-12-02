#include "common.h"

typedef struct Chan {
    char pad0[0xD6];
    s8 unkD6;
} Chan;

u8 *func_8002A13C(Chan *chan, u8 *p) {
    chan->unkD6 = 1;
    return p;
}
