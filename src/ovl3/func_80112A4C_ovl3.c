#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008184 (it takes two s32s) */
u8 *func_80008184(u8 *, s32);
#endif
void func_80112A0C_ovl3(u8 *, u8 *);
extern u8 D_801488B8[];

/* func_80112A4C_ovl3 - name: cachedName6(name)
 *
 * Overlay 3's copy of overlay 2's func_8010CBA0_ovl2: the text cache's copy of name under its address and kind 6,
 * filled by func_80112A0C_ovl3 (D_80148B8C followed by the name) when new. An empty name, or a full cache, gives the
 * empty text D_801488B8.
 *
 * Terms:
 *   text cache  the main program's 40 entries of 0x58 bytes (func_80008184): a text kept under a pair of numbers; a new
 *               entry starts with the byte 0xFF, so its caller fills it once.
 */
u8 *func_80112A4C_ovl3(u8 *s) {
    u8 *p;

    if (*s == 0) {
        return D_801488B8;
    }
#ifdef TARGET_PC
    /* PC: the cache func_80008184 keys its entries by two s32 numbers that it only compares and tests for 0; this file
     * passes the name's address as the first, so the PC passes its low 32 bits, as overlay 2's twin of this function,
     * func_8010CBA0_ovl2, does (its comment gives the reasons). */
    s32 nameKey = (s32)(uptr)s;
    p = func_80008184(nameKey, 6);
#else
    p = func_80008184(s, 6);
#endif
    if (p == NULL) {
        return D_801488B8;
    }
    if (*p == 0xFF) {
        func_80112A0C_ovl3(p, s);
    }
    return p;
}
