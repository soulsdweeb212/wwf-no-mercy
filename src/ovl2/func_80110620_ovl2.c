#include "common.h"

void bcopy(void *, void *, s32);
extern s16 D_8014B662[6];
extern s16 D_8014B66E[3];

void func_80110620_ovl2(s32 arg0, s32 arg1) {
    s16 buf[8];
    s32 j;
    s16 *q;
    s32 n;
    s32 i;

    if (arg1 != 0) {
        q = D_8014B66E;
        n = 3;
    } else {
        q = D_8014B662;
        n = 6;
    }
    buf[0] = arg0;
    j = 1;
    for (i = 0; i < n; i++) {
        if (q[i] != arg0) {
            buf[j++] = q[i];
        }
    }
    bcopy(buf, q, n * 2);
}
