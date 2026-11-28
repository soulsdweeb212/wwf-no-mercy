#include "common.h"

extern s8 D_8004FD28[];

void func_800186D4(u8 *arg0, u8 *arg1, s16 *arg2, s16 *arg3) {
    u32 i;
    u32 k;
    s8 *t;
    if (arg1 != NULL) {
        if (arg2 != NULL) {
            for (i = 0; i < 0x14; i++, arg2++) {
                if (*arg2 != 0) {
                    *(s16 *)(arg1 + (D_8004FD28[i] << 3)) = *arg2;
                }
            }
        }
        if (arg3 != NULL) {
            t = D_8004FD28;
            do {
                if (*arg3 != 0) {
                    *(s16 *)(arg1 + (*t << 3) + 4) = *arg3;
                    k = 0;
                    *(s16 *)(arg1 + (*t << 3) + 2) = (u16)*arg3 + 1;
                    do {
                        *(arg1 + (*t << 3) + k + 6) = *(arg0 + k + 1);
                        k++;
                    } while (k < 2);
                }
                t++;
                arg3++;
            } while (t < D_8004FD28 + 0x14);
        }
    }
}
