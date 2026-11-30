#include "common.h"

extern s32 D_800A10EC;
extern u32 D_800A957C;

s32 func_80109AB8_ovl2(void) {
    s32 r = -1;

    switch (D_800A957C & 0xFFF) {
    case 4:
        if (D_800A10EC & 1) {
            r = 0;
        } else if (D_800A10EC & 2) {
            r = 1;
        } else if (D_800A10EC & 4) {
            r = 2;
        }
        break;
    case 1:
        if (D_800A10EC & 1) {
            r = 0;
        } else if (D_800A10EC & 2) {
            r = 1;
        }
        break;
    case 0x200:
        break;
    default:
        if (D_800A10EC & 0x200) {
            r = 0;
        } else if (D_800A10EC & 0x100) {
            r = 2;
        }
        break;
    }
    return r;
}
