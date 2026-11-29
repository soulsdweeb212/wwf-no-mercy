#include "common.h"

extern u16 D_80097EEC[];
extern u16 D_80097F18[10][5];
extern u16 D_800BD4D0[];

s32 func_800EC1C4_ovl1(s32 arg0) {
    s32 i;
    s32 j;

    arg0 &= 0xFFF;
    for (j = 0; j < 4; j++) {
        if (arg0 == D_80097EEC[j]) {
            return 0;
        }
    }
    for (j = 0; j < 10; j++) {
        for (i = 0; i < 4; i++) {
            if (arg0 == (D_80097F18[j][i] & 0xFFF)) {
                return 0;
            }
        }
    }
    for (j = 0; j < 0x65; j++) {
        if (arg0 == D_800BD4D0[j]) {
            return 0;
        }
    }
    return -1;
}
