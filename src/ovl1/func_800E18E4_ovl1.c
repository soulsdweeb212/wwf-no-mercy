#include "common.h"

s32 func_800E17C0_ovl1(s16 *);
extern s32 D_800F5590;
extern s32 D_800F5594;
extern s16 ***D_80104470;
extern s32 D_801044D4;
extern s32 D_801044D8;
extern s32 D_80104510[];
extern s32 D_80104528[];
extern f32 D_80104540[];

void func_800E18E4_ovl1(s16 ***arg0) {
    s32 i = 0;
    s32 *q = D_80104528;
    s16 **p = *arg0;

    D_80104470 = arg0;
    D_801044D4 = 0;
    for (; i < 6; p++, q++, i++) {
        D_80104510[i] = func_800E17C0_ovl1(*p);
        D_80104540[i] = (*p)[D_80104510[i] * 2 - 2];
        *q = 0;
    }
    D_800F5590 = 0x21;
    D_801044D8 = 0;
    D_800F5594 = -1;
}
