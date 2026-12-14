#include "common.h"

typedef struct { u8 p0[4]; s32 state; u8 p1[4]; s16 f0C; u8 p2[0x18 - 0xE]; s32 f18; u8 p3[0x24 - 0x1C]; s32 f24; u8 p4[0x48 - 0x28]; s32 f48; u8 p5[0x68 - 0x4C]; f32 f68; u8 p6[0x8C - 0x6C]; SLOT_OF(s16) f8C; } St;
typedef struct { u8 p[0x14]; s32 f14; } Q;
typedef struct { u8 p[0xA2]; s16 fA2; } W;
extern f64 D_801505A8;
extern W *D_80159618;
extern St *D_8015A6F0;
extern Q *D_8016B8E8;
extern s16 func_800FD934();
extern void func_800FCEB4(s32);
void func_8010AEDC(void) {
    St *s = D_8015A6F0;
    switch (s->state) {
    case 0:
        if (s->f48 == 0x29) {
            s32 v;
            s->f18 = D_80159618->fA2;
            v = s->f18;
            v -= 6;
            s->f18 = v - SLOT_PTR(s16, s->f8C)[2];
            s->state++;
            return;
        }
        func_800FCEB4(0);
        return;
    case 1:
        s->f18 = s->f18 - 1;
        if (s->f18 < 0) {
            s->f0C = 0x4000;
            s->state++;
            return;
        }
        if (D_801505A8 < (f64)s->f68) {
            D_8015A6F0->f0C = func_800FD934();
            return;
        }
        break;
    case 2:
        if (s->f24 == 8) {
            if (D_8016B8E8->f14 == 0x22) {
                s->f0C = 0x4000;
                return;
            }
        } else {
            func_800FCEB4(0);
        }
        break;
    }
}
