#include "common.h"

typedef struct Chan {
    char pad0[0xB7];
    s8 unkB7;
} Chan;

u8 *func_8002A0B4(Chan *chan, u8 *p) {
    chan->unkB7 = 1;
    return p;
}
