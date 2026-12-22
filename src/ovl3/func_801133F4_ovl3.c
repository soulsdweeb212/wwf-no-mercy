#include "common.h"

u8 *func_80008184(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
s32 func_800DF3BC_ovl1(s32, s32);
#endif
s32 func_80113394_ovl3(u8 *);
extern u8 D_801488B8;

u8 *func_801133F4_ovl3(void) {
    u8 *p;

    if ((func_800DF3BC_ovl1(0x3A, 0) == 0) || (p = func_80008184(0x10000, 0x15), (p == NULL))) {
        return &D_801488B8;
    }
    if (*p == 0xFF) {
        func_80113394_ovl3(p);
    }
    return p;
}
