#include "common.h"

s32 func_80036AD0(s32 *, s32);
extern s32 D_801477C8;
extern s32 D_80150320;
extern s32 D_80150330;
extern s32 D_80150334;
extern s32 D_80150338;

void func_80113B2C_ovl5(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_80036AD0(&D_80150320, arg0);
    D_80150330 = arg1;
    D_80150338 = arg2;
    D_80150334 = arg3;
    D_801477C8 = arg4;
}
