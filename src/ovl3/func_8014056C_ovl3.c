#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif
#ifdef TARGET_PC
/* PC: D_8015A932 is no variable of its own: it is +0xA of screen 31 of the menus' screens D_80158360 (port_decls.h),
 * which overlay 1's files name D_8015A932_ovl3. */
#define D_8015A932 (D_80158360[31].unkA)
#endif

extern s32 D_800A9478;
#ifndef TARGET_PC /* on PC, a macro above */
extern u16 D_8015A932;
#endif

void *func_8014056C_ovl3(void) {
    return (D_8015A932 * 0xC) + (((s8 *)&D_800A9478 + 0x128));
}
