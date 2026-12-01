#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Ent;

void func_80147040_ovl3(Ent *arg0, Ent *arg1, s32 arg2) {
    s32 i;

    arg2--;
    for (i = 0; i < arg2; i++) {
        arg0[i].unk0 = arg1[i].unk0;
        arg0[i].unk4 = arg1[i].unk4;
        arg0[i].unk8 = arg1[i].unk8;
        arg0[i].unkC = arg1[i].unkC;
        arg0[i].unk10 = arg1[i].unk10;
    }
}
