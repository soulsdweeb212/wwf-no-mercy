#include "common.h"

#ifdef TARGET_PC
/* PC: bcopy with the types of its definition (src/main/bcopy.c; port.h renames it port_bcopy). */
void *bcopy(const void *, void *, s32);
#else
s32 bcopy(void *, s32, s32);
#endif
s32 func_80004EE8();
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800BD910, the bits this file reaches as D_800BD900 + 0x10 */
extern s32 D_800BD900;
#endif
#ifdef TARGET_PC
/* PC: D_800F6134 holds the address of the flash save image (func_800E49FC_ovl1), an s32 on the N64. */
extern u8 *D_800F6134;
#else
extern s32 D_800F6134;
#endif

/* func_800E2C44_ovl1 - name: saveBlock6B67()
 *
 * Copies the 0x19 bytes of the progress bits (D_800BD900 + 0x10, which func_800D9A5C_ovl1 names D_800BD910) to
 * +0x6B67 of the save image and saves it (func_80004EE8).
 */
void func_800E2C44_ovl1(void) {
#ifdef TARGET_PC
    /* PC: the progress bits (port_decls.h). */
    bcopy(D_800BD910, D_800F6134 + 0x6B67, 0x19);
#else
    bcopy(((s8 *)&D_800BD900 + 0x10), D_800F6134 + 0x6B67, 0x19);
#endif
    func_80004EE8();
}
