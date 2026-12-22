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
