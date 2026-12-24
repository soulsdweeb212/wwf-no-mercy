#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008184 (it takes two s32s) */
u8 *func_80008184(s32, s32);
#endif
#ifdef TARGET_PC
/* PC: the types of func_80112ABC_ovl3's definition (its second parameter is the address of a name). */
void func_80112ABC_ovl3(u8 *arg0, u8 *arg1);
#else
void func_80112ABC_ovl3(u8 *, s32);
#endif
extern u8 D_801488B8[];

/* func_80112AFC_ovl3 - name: cachedName26(name)
 *
 * As func_80112A4C_ovl3 with kind 0x1A: the text cache's copy of name, filled by func_80112ABC_ovl3 (D_80148B84 and
 * the name) when new; a full cache gives D_801488B8.
 *
 * Terms:
 *   text cache  the main program's 40 entries of 0x58 bytes (func_80008184): a text kept under a pair of numbers; a new
 *               entry starts with the byte 0xFF, so its caller fills it once.
 *
 * Worth knowing:
 *   - The C takes the name as an s32; the asm passes it on (from s1, the saved a0) as func_80112ABC_ovl3's second
 *     argument, which that function copies as a text. So it is the name's address.
 *   - No C file of the tree calls it (a table of the ROM's data may) (inferred).
 */
#ifdef TARGET_PC
/* PC: the N64's s32 parameter holds the address of a name: it goes to func_80112ABC_ovl3 as the name to copy (a1, from
 * s1, the saved a0). The PC takes it as a pointer, and gives the cache func_80008184 the address's low 32 bits as its
 * key, as func_80112A4C_ovl3 does (the cache only compares its keys and tests them for 0). */
u8 *func_80112AFC_ovl3(u8 *name) {
    s32 nameKey = (s32)(uptr)name;
    u8 *p = func_80008184(nameKey, 0x1A);

    if (p == NULL) {
        return D_801488B8;
    }
    if (*p == 0xFF) {
        func_80112ABC_ovl3(p, name);
    }
    return p;
}
#else
u8 *func_80112AFC_ovl3(s32 arg0) {
    u8 *p = func_80008184(arg0, 0x1A);

    if (p == NULL) {
        return D_801488B8;
    }
    if (*p == 0xFF) {
        func_80112ABC_ovl3(p, arg0);
    }
    return p;
}
#endif
