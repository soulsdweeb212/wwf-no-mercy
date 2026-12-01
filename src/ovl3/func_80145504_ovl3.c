#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    u8 pad114[0x26C];
    u8 unk380[16];
} Game;

extern Game D_800A9478;
void func_801454E0_ovl3(s32 *, s32, s32);

void func_80145504_ovl3(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i;
    s32 j;

    for (i = 0; i < arg2; i++) {
        arg1[i] = D_800A9478.unk380[i];
        arg0[i] = i;
    }
    for (i = 0; i < arg2 - 1; i++) {
        for (j = i; j < arg2; j++) {
            if (arg1[i] < arg1[j]) {
                func_801454E0_ovl3(arg1, i, j);
                func_801454E0_ovl3(arg0, i, j);
            }
        }
    }
}
