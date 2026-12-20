#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E27A0_ovl1 */
void func_800E27A0_ovl1(u8 *, u8 *, u8);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800AA044, the record this file reaches as D_800A9FD4 + 0x70 */
extern u8 D_800A9FD4[];
#endif
extern u8 D_800F5E04[];
extern u8 *D_800F6134;

/* func_800E3568_ovl1 - name: storeFieldsRecord(index)
 *
 * Packs the current fields record D_800AA044 (D_800A9FD4 + 0x70 in the code) into saved record index, with the
 * layout D_800F5E04[index] (func_800E27A0_ovl1).
 */
void func_800E3568_ovl1(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the fields record D_800A9FD4 + 0x70 is D_800AA044 (port_decls.h). */
    func_800E27A0_ovl1(D_800F6134 + (arg0 * 4 + 0x6E28), D_800AA044, D_800F5E04[arg0]);
#else
    func_800E27A0_ovl1(D_800F6134 + (arg0 * 4 + 0x6E28), D_800A9FD4 + 0x70, D_800F5E04[arg0]);
#endif
}
