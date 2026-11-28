#include "common.h"

extern char D_80159A30[], D_80159A79[];
u8 func_801162C8(void) {
    s32 i;
    s32 off = 0xA08;
    s32 r = 0;
    for (i = 3; i >= 0; i--) {
        u8 f;
        s32 t = r * 2;
        r = t;
        if (*(s16 *)(D_80159A30 + off) != -1) {
            f = D_80159A79[off];
            if (f & 8) {
            } else if (f & 0x10) r = t | 1;
        }
        off -= 0x358;
    }
    return r;
}
typedef struct { char pad[0x344]; u8 (*t)[2]; } S;
void func_80111FE0(S *a0, s32 *a1, s32 *a2) {
    s32 i, sum;
    *a1 = 0;
    sum = 0;
    for (i = 0; i < 30; i++) {
        *a1 += a0->t[i][0];
        sum += a0->t[i][1];
    }
    if (*a1 == 0) *a2 = 0;
    else *a2 = sum / *a1;
}
