#include "common.h"

s32 func_80109F88_ovl2(s32, s32);
extern s32 D_8009ED18;
extern s32 D_800A10D4;
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s32 D_800A9418;

void func_8010A7CC_ovl2(s32 arg0) {
    if (D_800A10D4 & 0x80) {
        D_800A93C4 = 0x1A;
    } else if (D_800A10D4 & 0x40) {
        D_800A93C4 = D_800A872C + arg0;
    } else {
        D_800A93C4 = D_800A872C + 1;
    }
    D_800A872C = func_80109F88_ovl2(D_800A93C4, 0);
    D_800A9418 = 0;
    D_800A10D4 = 0;
    D_8009ED18 = 0;
    D_800A93C4 = 0;
}
