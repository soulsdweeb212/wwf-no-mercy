#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_800BD910, the bits this file reaches as D_800BD900 + 0x10 */
extern u8 D_800BD900[];
#endif

/* Fills the 25 bytes at D_800BD900 + 0x10 with 0xFF. */
void func_800D9DA8_ovl1(void) {
    s32 v = 0xFF;
    s32 i = 0x18;
#ifdef TARGET_PC
    /* PC: the last of the 25 progress bytes (port_decls.h). */
    u8 *p = &D_800BD910[0x18];
#else
    u8 *p = D_800BD900 + 0x28;
#endif

    do {
        *p = v;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
