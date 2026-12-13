#include "common.h"

s32 func_80027494(s16);
s32 func_80027514(s16, s16, s16, s16, s16);
void func_800037BC(s32);
void func_80027D38(s32);
extern s16 D_80043626;
extern s32 D_80043620;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80062BFC */
extern s32 D_80062BFC;
#endif

s32 func_80003644(s16 a);

s32 func_8000367C(s16 a, s16 b, s16 c, s16 d, s16 e) {
    if (D_80043626 != 0) {
        return 0;
    } else {
        return func_80027514(a, b, c, d, e);
    }
}

