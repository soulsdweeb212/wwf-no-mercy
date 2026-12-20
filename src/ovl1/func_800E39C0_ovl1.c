#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800E2838_ovl1 and D_800AA044, the record this file reaches as D_800A9FD4 + 0x70;
 * D_800F6134 holds the address of the flash save image (func_800E49FC_ovl1), an s32 on the N64. */
extern u8 *D_800F6134;
#else
s32 func_800E2838_ovl1(s32, void *);
extern s32 D_800A9FD4;
extern s32 D_800F6134;
#endif

/* func_800E39C0_ovl1 - name: loadFieldsRecord6F94()
 *
 * Unpacks the 4-byte record at +0x6F94 of the save image into the current fields record D_800AA044 (D_800A9FD4 +
 * 0x70 in the code; func_800E2838_ovl1).
 */
void func_800E39C0_ovl1(void) {
#ifdef TARGET_PC
    /* PC: the fields record D_800A9FD4 + 0x70 is D_800AA044 (port_decls.h). */
    func_800E2838_ovl1(D_800F6134 + 0x6F94, D_800AA044);
#else
    func_800E2838_ovl1(D_800F6134 + 0x6F94, ((s8 *)&D_800A9FD4 + 0x70));
#endif
}
