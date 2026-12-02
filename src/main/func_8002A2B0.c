#include "common.h"

typedef struct Chan {
    char pad0[0x84];
    s32 unk84;
} Chan;

u8 *func_8002A2B0(Chan *chan, u8 *p) {
    chan->unk84 = 0;
    return p;
}
