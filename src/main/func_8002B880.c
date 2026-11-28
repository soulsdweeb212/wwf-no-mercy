#include "common.h"

extern s32 D_8008D500;
extern s32 D_8008D504;
extern s32 D_8008D508;
extern s32 D_8008D50C;

s32 func_8002B880(s32 a0, s32 a1, u32 a2, s32 a3) {
    s32 v1;
    s32 v0;
    v1 = ((((u32)(a0 * a1 + a2 - 1) / a2) / 184) + 1) * 184;
    D_8008D500 = v1;
    D_8008D504 = v1 - 184;
    D_8008D508 = v1 + 184;
    v0 = (u32)(v1 * a3) / 100;
    D_8008D50C = v0;
    v0 += 184;
    return v1 + v0;
}
