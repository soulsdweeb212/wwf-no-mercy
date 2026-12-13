#include "common.h"

s32 func_8012E0DC();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_8012E294 */
s32 func_8012E13C();
s32 func_8012E294();
#endif

s32 func_800EBA84(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 v;
    v = func_8012E294(arg1, *(s32 *)(arg0 + 0x10C));
    if (func_8012E0DC(v) < arg2) {
        *(s32 *)(arg0 + 0x10C) = arg1;
        *(u16 *)(arg0 + 0x8A) |= arg3;
        return 1;
    }
    if (v < 0) v = -arg2;
    else v = arg2;
    *(s32 *)(arg0 + 0x10C) = func_8012E13C(*(s32 *)(arg0 + 0x10C), v);
    return 0;
}
