#include "common.h"

s32 func_8000AE78(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares these four functions */
s32 func_8000B4B8(s32, s32);
s32 func_8000B5E8(s32);
void func_800E299C_ovl1(u8 *, s32);
void func_800E2AC0_ovl1(u8 *, s32);
#endif
extern u8 *D_800F6134;
extern u8 *D_80104BD0;

/* func_800E3330_ovl1 - name: packWrestlerIntoImage(id)
 *
 * saveWrestler (func_800E31C4_ovl1) without the flash save at the end.
 */
void func_800E3330_ovl1(s32 arg0) {
    s32 n = func_8000AE78(arg0);
    s32 i = 0;
    u8 *q;

    if (n < 0x54) {
        u8 *p = D_800F6134 + (n * 0x114 - 0x114);

        do {
            func_800E299C_ovl1(p, func_8000B4B8(n, i));
            i++;
            p += 0x44;
        } while (i < 4);
        if (n >= 0x41) {
            q = (n * 0xDC + 0x2314) + D_800F6134;
            func_800E2AC0_ovl1(q, func_8000B5E8(arg0));
        }
    } else {
        u8 *p = D_80104BD0 + (n * 0x114 - 0x5A90);

        do {
            func_800E299C_ovl1(p, func_8000B4B8(n, i));
            i++;
            p += 0x44;
        } while (i < 4);
        q = (n * 0xDC - 0x34C8) + D_80104BD0;
        func_800E2AC0_ovl1(q, func_8000B5E8(arg0));
    }
}
