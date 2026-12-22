#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 */
extern s8 *func_80007F94();
#endif
extern u8 D_80154A50;
extern u8 D_80154A54;

#ifdef TARGET_PC
/* PC: the N64 function's first call of func_80007F94 passes no arguments: its own a0 and a1 (dst and src) reach that
 * call unchanged (only a2 is moved, into s0, before the jal). The PC takes them as pointers and passes them on. */
u8 *func_80112920_ovl3(u8 *dst, u8 *src, u8 *suffix) {
    u8 *p = func_80007F94(dst, src);
    if (suffix != NULL && *suffix != 0) {
        u8 *afterOpen = func_80007F94(p, &D_80154A50);
        u8 *afterSuffix = func_80007F94(afterOpen, suffix);
        p = func_80007F94(afterSuffix, &D_80154A54);
    }
    *p = 0;
    return p;
}
#else
s8 *func_80112920_ovl3(s32 a0, s32 a1, u8 *arg2) {
    s8 *p = func_80007F94();
    if (arg2 != 0 && *arg2 != 0) {
        p = func_80007F94(func_80007F94(func_80007F94(p, &D_80154A50), arg2), &D_80154A54);
    }
    *p = 0;
    return p;
}
#endif
