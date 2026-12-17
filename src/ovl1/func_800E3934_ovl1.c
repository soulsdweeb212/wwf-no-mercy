#include "common.h"

#ifdef TARGET_PC
/* PC: D_800F6134 holds the address of the flash save image (func_800E49FC_ovl1), an s32 on the N64. */
extern u8 *D_800F6134;
#else
extern s32 D_800F6134;
#endif

/* func_800E3934_ovl1 - name: saveArea6D5C()
 *
 * Returns the address of the 0xC4 bytes at +0x6D5C of the save image (func_800E45A0_ovl1 clears them).
 */
#ifdef TARGET_PC
/* PC: the place it returns is an address, an s32 on the N64; port_decls.h declares it void *, because each caller
 * reads it through a view of its own. */
void *func_800E3934_ovl1(void) {
    return D_800F6134 + 0x6D5C;
}
#else
s32 func_800E3934_ovl1(void) {
    return D_800F6134 + 0x6D5C;
}
#endif
