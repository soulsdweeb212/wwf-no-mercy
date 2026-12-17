#include "common.h"

#ifdef TARGET_PC
/* PC: bcopy with the types of its definition (src/main/bcopy.c; port.h renames it port_bcopy). */
void *bcopy(const void *, void *, s32);
#else
s32 bcopy(void *, s32, s32);
#endif
s32 func_80004EE8();
extern s32 D_800BD900;
#ifdef TARGET_PC
/* PC: D_800F6134 holds the address of the flash save image (func_800E49FC_ovl1), an s32 on the N64. */
extern u8 *D_800F6134;
#else
extern s32 D_800F6134;
#endif

/* func_800E2C44_ovl1 - name: saveBlock6B67()
 *
 * Copies 0x19 bytes from D_800BD900 + 0x10 to +0x6B67 of the save image and saves it (func_80004EE8).
 */
void func_800E2C44_ovl1(void) {
    bcopy(((s8 *)&D_800BD900 + 0x10), D_800F6134 + 0x6B67, 0x19);
    func_80004EE8();
}
