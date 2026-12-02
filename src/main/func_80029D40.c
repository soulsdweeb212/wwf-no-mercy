#include "common.h"

typedef struct Chan {
    char pad0[0xB8];
    s8 unkB8;
} Chan;

u8 *func_80029D40(Chan *chan, u8 *p) {
    chan->unkB8 = 0;
    return p;
}
