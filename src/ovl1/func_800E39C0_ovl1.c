#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800E2838_ovl1; D_800F6134 holds the address of the flash save image
 * (func_800E49FC_ovl1), an s32 on the N64. */
extern s32 D_800A9FD4;
extern u8 *D_800F6134;
#else
s32 func_800E2838_ovl1(s32, void *);
extern s32 D_800A9FD4;
extern s32 D_800F6134;
#endif

void func_800E39C0_ovl1(void) {
    func_800E2838_ovl1(D_800F6134 + 0x6F94, ((s8 *)&D_800A9FD4 + 0x70));
}
