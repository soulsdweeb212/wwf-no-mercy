#include "common.h"

s32 bzero(s32 *, s32);
s32 func_80039010(s32 *, s32, s32, s32 *, s32);
extern s32 D_80063270;
extern s32 D_80063330;
extern s8 D_8006334F;

void func_800051A8(void) {
    bzero(&D_80063330, 0x20);
    D_8006334F = 0;
    if (func_80039010(&D_80063270, 1, 0x4000, &D_80063330, 0x20) == 0) {
        bzero(&D_80063330, 0x20);
        D_8006334F = 0xA;
        func_80039010(&D_80063270, 1, 0, &D_80063330, 0x20);
    }
}
