#include "common.h"

extern s32 D_80053160;
extern s32 D_8008D500;
extern s32 D_8008D504;
extern s32 D_8008D508;
extern u32 D_8008D50C;

s32 func_8002B924(u32 arg0) {
    if ((u32) (D_8008D50C + 0xB8) < arg0) {
        if (D_80053160 != 0) {
            D_80053160 = 0;
            return D_8008D504;
        }
        goto block_7;
    }
    if (arg0 < (u32) D_8008D50C) {
        if (D_80053160 != 0) {
            D_80053160 = 0;
            return D_8008D508;
        }
        goto block_7;
    }
    D_80053160 = 1;
block_7:
    return D_8008D500;
}
