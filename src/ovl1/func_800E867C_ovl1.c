#include "common.h"

extern u8 D_800F65A8[];
extern u16 D_800F6702;
extern u16 D_800F6850[];

s32 func_800E867C_ovl1(s32 arg0) {
    s32 found = 0;
    s32 i;
    s32 pad[1];

    for (i = 0; i < D_800F6702; i++) {
        u8 c = D_800F65A8[i];

        if (c == 0x72) {
            found = 1;
        }
        if (arg0 == D_800F6850[c]) {
            return found;
        }
    }
    return -1;
}
