#include "common.h"

extern u8 D_80052D18[];
extern u16 D_8009FDEA;

s32 func_80025C48(s32 a) {
    s32 i, j;
    u32 m;
    s32 one;
    for (j = 0, i = 0, one = 1, m = D_8009FDEA; i < 12; i++, j++) {
        if (a == D_80052D18[i]) {
            return (m & (one << j)) == 0;
        }
    }
    return 1;
}
