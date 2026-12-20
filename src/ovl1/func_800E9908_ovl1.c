#include "common.h"

s32 func_800E845C_ovl1(s32, s32);
#ifdef TARGET_PC
/* PC: func_800E84CC_ovl1 returns a u16, as its definition does. */
u16 func_800E84CC_ovl1(s32);
#else
s32 func_800E84CC_ovl1(s32);
#endif
s32 func_800E8608_ovl1(s32, s32);
#ifdef TARGET_PC
/* PC: port_decls.h declares D_801056A8[4]; the N64's name of its entry 1 reaches it through it (pc_rules 3.8), and
 * entry 0 is written [0]. */
#define D_801056AC D_801056A8[1]
#else
extern s32 D_801056A8;
extern s32 D_801056AC;
#endif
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
#ifdef TARGET_PC /* PC: D_801056A8 is an array of 4: its entry 0 by index */
    if ((r & 0x400) && arg0 == (arg0 / 10) * 10) {
        D_801056A8[0] = func_800E845C_ovl1(-1, arg0 + 2);
        D_801056AC = func_800E845C_ovl1(-1, arg0 + 3);
    } else {
        D_801056A8[0] = func_800E845C_ovl1(-1, arg0);
        D_801056AC = func_800E845C_ovl1(-1, arg0 + 1);
    }
#else
    if ((r & 0x400) && arg0 == (arg0 / 10) * 10) {
        D_801056A8 = func_800E845C_ovl1(-1, arg0 + 2);
        D_801056AC = func_800E845C_ovl1(-1, arg0 + 3);
    } else {
        D_801056A8 = func_800E845C_ovl1(-1, arg0);
        D_801056AC = func_800E845C_ovl1(-1, arg0 + 1);
    }
#endif
    return r;
}
