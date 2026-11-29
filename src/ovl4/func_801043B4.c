#include "common.h"

typedef struct { char p0[0x14]; s32 f14; char p1[0x8C]; s16 fA4; char p2[0x24A]; u8 f2F0; } A;
typedef struct { char p[0x20]; s32 f20; } B;
extern A *D_80159618;
extern B *D_8015A6F0;
s32 func_8012E040(s32);
s32 func_801043B4(void) {
    s32 r = 0;
    if (D_80159618->f14 == 0x50) {
        if (func_8012E040(D_8015A6F0->f20) != 0) {
            r = D_80159618->f2F0 - D_80159618->fA4 - 1;
            r = r & (~r >> 31);
        }
    }
    return r;
}
