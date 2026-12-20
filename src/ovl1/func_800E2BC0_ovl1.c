#include "common.h"

void func_800E2B44_ovl1(s32, u8 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800AA044, the record this file reaches as D_800A9FD4 + 0x70 */
extern u8 D_800A9FD4[];
#endif

/* func_800E2BC0_ovl1 - name: selectFieldsRecord(index)
 *
 * Makes fields record number index the current one: getFieldsRecord (func_800E2B44_ovl1) into D_800AA044, which the
 * code names D_800A9FD4 + 0x70.
 */
void func_800E2BC0_ovl1(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the fields record D_800A9FD4 + 0x70 is D_800AA044 (port_decls.h). */
    func_800E2B44_ovl1(arg0, D_800AA044);
#else
    func_800E2B44_ovl1(arg0, D_800A9FD4 + 0x70);
#endif
}
