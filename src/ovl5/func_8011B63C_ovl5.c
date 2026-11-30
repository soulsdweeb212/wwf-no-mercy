#include "common.h"

extern u8 D_8014C708[];   /* "Error" */
u8 *func_801084CC_ovl5(s32);

u8 *func_8011B63C_ovl5(s32 arg0, u8 *arg1, s32 arg2, s16 *arg3) {
    u8 *q = NULL;
    u8 *p = func_801084CC_ovl5(0x4A54) + 8;
    s32 n = *p++;
    s32 i;

    if (arg0 < 0) {
        *arg1 = n;
        return arg1;
    }
    if (arg0 >= n) {
        func_80036AD0(arg1, D_8014C708);
        return arg1;
    }
    arg0++;
    while (arg0 != 0) {
        q = p++;
        while (*p != 0) {
            p++;
        }
        p++;
        for (i = 0; i < arg2; i++) {
            if (arg3[i] == *q) {
                break;
            }
        }
        if (i == arg2) {
            arg0--;
        }
    }
    *arg1 = q[0];
    bcopy(&q[1], arg1 + 1, func_8003D7C0(&q[1]) + 1);
    return arg1;
}
