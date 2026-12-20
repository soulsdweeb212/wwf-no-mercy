#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_800BD910, the bits this file reaches as D_800BD900 + 0x10 */
extern u8 D_800BD900[];
#endif

/* func_800D9D84_ovl1 - name: clearAllProgress()
 *
 * Clears all 25 bytes of the progress bits (D_800BD900 + 0x10 to + 0x28), from the last byte back.
 */
void func_800D9D84_ovl1(void) {
    s32 i;
    u8 *p;

    i = 0x18;
#ifdef TARGET_PC
    /* PC: the last of the 25 progress bytes (port_decls.h). */
    p = &D_800BD910[0x18];
#else
    p = D_800BD900 + 0x28;
#endif
    do {
        *p = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
