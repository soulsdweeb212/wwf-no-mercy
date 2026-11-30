#include "common.h"

s32 func_80113BA4_ovl5(u8 *);

/* Copies a 31-character field without its trailing blanks. */
void func_80113BDC_ovl5(u8 *arg0, u8 *arg1) {
    s32 i;
    s32 n;

    n = func_80113BA4_ovl5(arg1);
    for (i = 0; i < n; i++) {
        *arg0++ = *arg1++;
    }
    *arg0 = 0;
}
