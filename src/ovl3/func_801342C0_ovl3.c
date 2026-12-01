#include "common.h"

typedef struct {
    u8 pad0[4];
    u8 unk4[1][9];
} Unk800A875C;

extern Unk800A875C D_800A875C;

void func_801342C0_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    u8 old = D_800A875C.unk4[arg0][arg1];

    D_800A875C.unk4[arg0][arg1] = arg2;
    for (i = 0; i < 8; i++) {
        if (i != arg1 && D_800A875C.unk4[arg0][i] == arg2) {
            D_800A875C.unk4[arg0][i] = old;
            break;
        }
    }
}
