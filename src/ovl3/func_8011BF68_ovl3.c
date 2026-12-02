#include "common.h"

typedef struct Vtx {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    char pad6[2];
    s16 unk8;
    s16 unkA;
} Vtx;

void func_8011BF68_ovl3(Vtx *vtx, s16 arg1, s16 arg2, s32 arg3, s32 arg4) {
    vtx->unk0 = arg1;
    vtx->unk2 = arg2;
    vtx->unk4 = 0;
    vtx->unk8 = arg3 << 5;
    vtx->unkA = arg4 << 5;
}
