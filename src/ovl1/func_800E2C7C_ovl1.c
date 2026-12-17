#include "common.h"

#ifdef TARGET_PC
/* PC: bcopy with the types of its definition (src/main/bcopy.c; port.h renames it port_bcopy). D_800F6134 holds the
 * address of the flash save image (func_800E49FC_ovl1), an s32 on the N64. */
void *bcopy(const void *, void *, s32);
extern s32 D_800BD900;
extern u8 *D_800F6134;
#else
s32 bcopy(s32, void *, s32);
extern s32 D_800BD900;
extern s32 D_800F6134;
#endif

void func_800E2C7C_ovl1(void) {
    bcopy(D_800F6134 + 0x6B67, ((s8 *)&D_800BD900 + 0x10), 0x19);
}
