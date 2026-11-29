#include "common.h"

typedef struct {
    u8 pad0[0x310];
    s8 unk310;
    s8 unk311;
    s16 unk312;
    s16 unk314;
    s16 unk316;
} Unk80106128;

extern Unk80106128 *D_80106128;

void func_800E61FC_ovl1(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 end = arg0 + 1;
    s32 i;
    Unk80106128 *p;

    if (arg0 < 0) {
        arg0 = 0;
        end = 4;
    }
    for (i = arg0, p = &D_80106128[i]; i < end; i++, p++) {
        p->unk310 = arg4;
        p->unk311 = arg5;
        p->unk312 = arg1;
        p->unk314 = arg2;
        p->unk316 = arg3;
    }
}
