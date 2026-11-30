#include "common.h"

u8 *func_801084CC_ovl5(s32);

s32 func_8011B87C_ovl5(s32 arg0, u8 *arg1, s32 arg2, s16 *arg3) {
    u8 *p = func_801084CC_ovl5(0x4A54) + 8;
    s32 n = *p++;
    s32 i;
    s32 j;
    s32 r;
    
    if (arg3 == NULL) {
        arg2 = 0;
    }
    r = 0;
    for (j = 0; j < n; j++) {
        if (arg0 == *p) {
            break;
        }
        for (i = 0; i < arg2; i++) {
            if (arg3[i] == *p) {
                break;
            }
        }
        if (i == arg2) {
            r++;
        }
        p++;
        while (*p != 0) {
            p++;
        }
        p++;
    }
    if (j != n) {
        *arg1 = *p++;
        bcopy(p, arg1 + 1, func_8003D7C0(p) + 1);
    }
    return r;
}
