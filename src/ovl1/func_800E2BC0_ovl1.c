#include "common.h"

void func_800E2B44_ovl1(s32, u8 *);
extern u8 D_800A9FD4[];

/* func_800E2BC0_ovl1 - name: selectFieldsRecord(index)
 *
 * Makes fields record number index the current one: getFieldsRecord (func_800E2B44_ovl1) into D_800AA044, which the
 * code names D_800A9FD4 + 0x70.
 */
void func_800E2BC0_ovl1(s32 arg0) {
    func_800E2B44_ovl1(arg0, D_800A9FD4 + 0x70);
}
