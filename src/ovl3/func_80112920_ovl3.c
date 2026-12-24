#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 */
extern s8 *func_80007F94();
#endif
extern u8 D_80154A50;
extern u8 D_80154A54;

/* func_80112920_ovl3 - name: copyWithSuffix(dst, src, suffix)
 *
 * Copies the text src to dst and, when suffix is a text that is not empty, adds D_80154A50, suffix and D_80154A54
 * after it. Ends the result with 0 and returns the address of that 0.
 *
 * Terms:
 *   text cache  the main program's 40 entries of 0x58 bytes (func_80008184): a text kept under a pair of numbers; a new
 *               entry starts with the byte 0xFF, so its caller fills it once.
 *
 * Worth knowing:
 *   - The C declares only the suffix: the first copy (func_80007F94, stpcpy) is called with no arguments and gets the
 *     function's own a0 and a1 (dst and src), which nothing changes before that call.
 *   - func_8011298C_ovl3 fills a text cache entry with it (inferred: "name & name2"); func_801171AC_ovl3 writes a
 *     titled name with it.
 */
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
