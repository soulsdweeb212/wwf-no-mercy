#include "common.h"

typedef struct Chan {
    char pad0[8];
    s32 unk8;
    char padC[0x28];
    s32 unk34;
    s32 unk38;
    char pad3C[8];
    s32 unk44;
    char pad48[0x2C];
    s32 unk74;
    s32 unk78;
} Chan;

s32 func_80029CD0(Chan *chan) {
    chan->unk38 = 0;
    chan->unk34 = 0;
    chan->unk74 = 0;
    chan->unk78 = 0;
    chan->unk44 = 0;
    chan->unk8 = 0;
    return 0;
}
