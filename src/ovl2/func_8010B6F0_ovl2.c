#include "common.h"

extern s32 D_80125824;
extern s32 D_80133C20;
extern s16 *D_80133C28;

s32 func_8010B6F0_ovl2(void) {
    s32 r = 0;

    if (D_80133C28 != NULL) {
        D_80125824++;
        if (D_80125824 >= (D_80133C28[D_80133C20 + 1] & 0xFFF)) {
            D_80125824 = 0;
            D_80133C20 += 2;
            if (D_80133C28[D_80133C20] < 0) {
                D_80133C20 = D_80133C28[D_80133C20 + 1] * 2;
                r = -1;
            }
        }
    }
    return r;
}
