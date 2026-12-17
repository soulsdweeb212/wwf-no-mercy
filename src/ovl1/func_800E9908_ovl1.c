#include "common.h"

s32 func_800E845C_ovl1(s32, s32);
#ifdef TARGET_PC
/* PC: func_800E84CC_ovl1 returns a u16, as its definition does. */
u16 func_800E84CC_ovl1(s32);
#else
s32 func_800E84CC_ovl1(s32);
#endif
s32 func_800E8608_ovl1(s32, s32);
extern s32 D_801056A8;
extern s32 D_801056AC;
extern s32 D_80105814;
extern s32 D_801066DC;

/* func_800E9908_ovl1 - name: lookupEntry(code)
 *
 * Looks up code (func_800E84CC_ovl1) and returns the flags found; keeps their high byte in D_801066DC,
 * func_800E8608_ovl1(-1, code) in D_80105814, and two values of D_800F6EE4 (lookupValue(-1, code) and the next, or code
 * + 2 and + 3 when flag 0x400 is set and code is a multiple of 10) in D_801056A8 and D_801056AC.
 */
s32 func_800E9908_ovl1(s32 arg0) {
    s32 r;

    r = func_800E84CC_ovl1(arg0);
    D_801066DC = r & 0xFF00;
    D_80105814 = func_800E8608_ovl1(-1, arg0);
    if ((r & 0x400) && arg0 == (arg0 / 10) * 10) {
        D_801056A8 = func_800E845C_ovl1(-1, arg0 + 2);
        D_801056AC = func_800E845C_ovl1(-1, arg0 + 3);
    } else {
        D_801056A8 = func_800E845C_ovl1(-1, arg0);
        D_801056AC = func_800E845C_ovl1(-1, arg0 + 1);
    }
    return r;
}
