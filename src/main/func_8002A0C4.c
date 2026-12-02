#include "common.h"

typedef struct Chan {
    char pad0[0xB9];
    u8 unkB9;
} Chan;

u8 *func_8002A0C4(Chan *chan, u8 *p) {
    chan->unkB9 = *p;
    return p + 1;
}
