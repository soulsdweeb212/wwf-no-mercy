#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E7558_ovl1 and func_800E75E0_ovl1 (both return a u16) */
s32 func_800E7558_ovl1(s32, s32);
s32 func_800E75E0_ovl1(s32, s32);
#endif
extern u16 D_800F6EE4[];
extern u16 *D_800F8804;
extern u16 *D_801064A8;

/* func_800E845C_ovl1 - name: lookupValue(group, index)
 *
 * D_800F6EE4 of the number of (group, index): D_800F8804[index] for group < 0, func_800E75E0_ovl1(group, index) for
 * index >= 0; for group >= 0 and index < 0, func_800E7558_ovl1(group, D_801064A8[group] & 0xFFF) instead.
 */
s32 func_800E845C_ovl1(s32 arg0, s32 arg1) {
    s32 r;

    if (arg0 < 0) {
        r = D_800F6EE4[D_800F8804[arg1]];
    } else if (arg1 >= 0) {
        r = D_800F6EE4[func_800E75E0_ovl1(arg0, arg1)];
    } else {
        r = func_800E7558_ovl1(arg0, D_801064A8[arg0] & 0xFFF);
    }
    return r;
}
