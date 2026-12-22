#include "common.h"

extern u8 D_8010555A[];
extern s32 D_801582A8;
extern s32 D_801582AC;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013DDB8_ovl3 (it returns a u8) */
s32 func_8013DDB8_ovl3(s32);
#endif

s32 func_8013ECF0_ovl3(void) {
    if (D_801582AC >= func_8013DDB8_ovl3(D_801582A8) - 1) {
        return 0;
    }
    return -(D_8010555A[D_801582AC] != 0);
}
