#include "common.h"

extern char D_80159A30[], D_80159A79[];
u8 func_801162C8(void);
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
