#include "common.h"

#ifdef TARGET_PC
/* PC: bcopy with the types of its definition (src/main/bcopy.c; port.h renames it port_bcopy). D_800F6134 holds the
 * address of the flash save image (func_800E49FC_ovl1), an s32 on the N64. */
void *bcopy(const void *, void *, s32);
extern u8 *D_800F6134;
#else
s32 bcopy(s32, s32 *, s32);
extern s32 D_800F6134;
#endif
extern s32 D_801582C8;

/* func_800E4420_ovl1 - name: loadBlock6BD0()
 *
 * Copies the 0x60 bytes at +0x6BD0 of the save image (24 words) to D_801582C8. func_800E43DC_ovl1 saves one word.
 */
void func_800E4420_ovl1(void) {
    bcopy(D_800F6134 + 0x6BD0, &D_801582C8, 0x60);
}
