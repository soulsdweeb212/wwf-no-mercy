#include "common.h"

s32 func_800E15E0(void *, s32, s32);
u8 func_800E161C(s32);
extern char D_80155F90;

s32 func_800E175C(u8 arg0) {
    s32 b, a, i, j, x, y;
    s32 v;
    b = 0;
    a = 5;
    v = func_800E161C(arg0);
    x = (v & 0xF) * 10;
    y = v & 0xF0;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 10; j++) {
            if (func_800E15E0(&D_80155F90, x + j, y + i) & 0xFF) {
                if (j < a) a = j;
                if (b < j) b = j;
            }
        }
    }
    return a + b + 2;
}
