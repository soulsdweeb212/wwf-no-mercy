#include "common.h"

typedef struct { char p0[4]; s32 state; char p1[4]; u16 u0C; char p2[2]; u16 u10; char p3[0xE]; s32 i20; char p4[0x32]; s16 s56; char p5[8]; f32 f60; } A;
typedef struct { char p0[0x14]; s32 v14; char p1[0x6A]; u16 flags; } B;
typedef struct { char p0[0x14]; s32 v14; char p1[0xF4]; int v10C; } C;
extern A *D_8015A6F0;
extern C *D_80159618;
extern B *D_8016B8E8;
extern u16 D_8014D258[];
extern f64 D_801504A0;
extern f64 D_801504A8;
s32 func_8012E040(s32);
s32 func_8012E1CC(s32);
void func_800FCEB4(s32);

void func_80108238(void) {
    s32 s0;
    switch (D_8015A6F0->state) {
    case 0:
        s0 = func_8012E1CC(D_80159618->v10C);
        if (func_8012E040(0x1F4)) s0 += 2; else s0 -= 2;
        D_8015A6F0->u10 = D_8014D258[s0 & 7];
        D_8015A6F0->state++;
        break;
    case 1:
        if (D_8016B8E8->v14 == 1) {
            if ((D_8016B8E8->flags & 2) || !(D_8015A6F0->f60 < D_801504A0) ||
                !func_8012E040(func_8012E040((s32)(D_8015A6F0->i20 * D_801504A8)))) {
                D_8015A6F0->u0C = D_8015A6F0->u10;
            } else {
                func_800FCEB4(0x2F);
                return;
            }
        } else {
            func_800FCEB4(0);
        }
        if (D_8015A6F0->s56 != D_80159618->v14) func_800FCEB4(0);
        break;
    }
}
