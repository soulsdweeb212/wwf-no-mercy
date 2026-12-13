#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AAF4 */
s16 func_8000AAF4(s16, s32);
#endif
extern s16 D_80159070;
extern s16 D_80159072;

s32 func_800E22D8(s16 arg0, s32 arg1) {
    s16 id;

    D_80159072 = arg0;
    if ((arg0 < 0) || (id = func_8000AAF4(arg0, arg1 & 0xFFFF), D_80159070 = id, (((u32) (id & 0xFFFF) < 0x50U) == 0))) {
        D_80159070 = -1;
    }
    return D_80159070 > 0;
}
