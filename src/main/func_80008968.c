#include "common.h"

s32 func_80007F34(u8 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008720, func_80008824, func_80008AEC and func_8000A888 */
s32 func_80008720();
s32 func_80008824(s32);
s32 func_80008AEC(u8 *, s32, s32, s32, s32, s32);
u8 *func_8000A888(s32, s32);
#endif

s32 func_80008968(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 id;
    s32 w;
    s32 width;
    u8 *p;
    s32 x;

    id = func_80008720();
    p = func_8000A888(id, func_80008824(arg0));
    width = 0;
    x = arg2;
    if (*p != 0) {
        do {
            w = func_80008AEC(p, arg1, x, arg3, arg4, arg5);
            p = &p[func_80007F34(p)];
            if (arg5 & 2) {
                x -= w;
            } else {
                x += w;
            }
            width += w;
        } while (*p != 0);
    }
    return width;
}
