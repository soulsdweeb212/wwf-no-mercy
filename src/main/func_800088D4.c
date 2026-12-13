#include "common.h"

s32 func_80007F34(u8 *);
s32 func_80008594(u8 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008720, func_80008824 and func_8000A888 */
s32 func_80008720();
s32 func_80008824(s32);
u8 *func_8000A888(s32, s32);
#endif

s32 func_800088D4(s32 arg0, s32 arg1) {
    s32 id;
    s32 w;
    s32 width;
    u8 *p;

    id = func_80008720();
    p = func_8000A888(id, func_80008824(arg0));
    width = 0;
    if (*p != 0) {
        do {
            w = func_80008594(p, arg1);
            p = &p[func_80007F34(p)];
            width += w;
        } while (*p != 0);
    }
    return width;
}
