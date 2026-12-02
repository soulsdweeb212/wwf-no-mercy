#include "common.h"

s32 func_800037BC(s32);
s32 func_80027214(s32);
extern s32 D_80043620;
extern s16 D_80043624;
extern s16 D_80043626;

s32 func_80003754(s32 arg0) {
    if (D_80043626 != 0) {
        return 0;
    }
    if (arg0 != 0) {
        func_800037BC(0);
        D_80043620 = func_80027214(arg0);
        D_80043624 = 0x80;
    }
    return D_80043620;
}
