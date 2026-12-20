#include "common.h"

#ifdef TARGET_PC
/* PC: bcopy with the types of its definition (src/main/bcopy.c; port.h renames it port_bcopy). D_800F6134 holds the
 * address of the flash save image (func_800E49FC_ovl1), an s32 on the N64. port_decls.h declares D_800BD910, the bits
 * this file reaches as D_800BD900 + 0x10. */
void *bcopy(const void *, void *, s32);
extern u8 *D_800F6134;
#else
s32 bcopy(s32, void *, s32);
extern s32 D_800BD900;
extern s32 D_800F6134;
#endif

/* func_800E2C7C_ovl1 - name: loadBlock6B67()
 *
 * Copies the 0x19 bytes at +0x6B67 of the save image back to the progress bits (D_800BD900 + 0x10, which
 * func_800D9A5C_ovl1 names D_800BD910): saveBlock6B67, the other way.
 */
void func_800E2C7C_ovl1(void) {
#ifdef TARGET_PC
    /* PC: the progress bits (port_decls.h). */
    bcopy(D_800F6134 + 0x6B67, D_800BD910, 0x19);
#else
    bcopy(D_800F6134 + 0x6B67, ((s8 *)&D_800BD900 + 0x10), 0x19);
#endif
}
