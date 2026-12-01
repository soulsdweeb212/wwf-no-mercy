#include "common.h"

typedef struct {
    u8 pad0[0x12];
    u8 unk12;
    u8 unk13; /* 1 = another entry follows */
} Ent;

void func_80146FE8_ovl3(Ent *arg0, s32 (*arg1)[4], s32 arg2, s32 arg3) {
    s32 i;

    i = 0;
    do {
        if (arg0[i].unk12 == 2) {
            arg0[i].unk12 = 0;
        }
    } while (arg0[i++].unk13 == 1);
    for (i = 0; i < arg2; i++) {
        if (arg3 == 0) {
            arg1[i][0] = 0;
        }
        if (arg3 == 1) {
            arg1[i][1] = 0;
        }
    }
}
