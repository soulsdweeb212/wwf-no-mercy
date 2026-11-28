#include "common.h"

extern s32 func_800037BC(s32);
extern s32 func_80027514(s16, s16, s16, s16, s32);
extern s32 func_80027D38(s32);
extern s32 D_80043620;
extern s16 D_80043624;
extern s16 D_80043626;
extern s32 D_80062BFC;

s32 func_80003848(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    if (D_80043626 != 0) return 0;
    func_800037BC(0);
    func_80027D38(D_80062BFC);
    D_80043620 = func_80027514(arg0, arg1, arg2, arg3, arg4);
    D_80043624 = arg1;
    return D_80043620;
}
