#include "common.h"

extern u16 D_80097EEC[];
extern u16 D_800BD4D0[];

s32 func_800EBE94_ovl1(s32 arg0, s32 arg1) {
    s32 i;

    if (arg1 != 0) {
        for (i = 0; i < 0x65; i++) {
            if (arg0 == D_800BD4D0[i]) {
                return 0;
            }
        }
        return -1;
    }
    for (i = 0; i < 4; i++) {
        if (arg0 == D_80097EEC[i]) {
            return 0;
        }
    }
    return -1;
}
