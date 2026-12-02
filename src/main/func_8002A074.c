#include "common.h"

typedef struct Chan {
    char pad0[0x68];
    s32 unk68;
    char pad6C[0x69];
    s8 unkD5;
} Chan;

u8 *func_8002A074(Chan *chan, u8 *p) {
    chan->unkD5 = 0;
    chan->unk68 = 0;
    return p;
}
