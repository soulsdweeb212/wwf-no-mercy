#include "common.h"

void func_800E2838_ovl1(u8 *, u8 *);
extern u8 D_800A9FD4[];
extern u8 *D_800F6134;

/* func_800E3534_ovl1 - name: loadFieldsRecord(index)
 *
 * Unpacks saved record index (4 bytes at +0x6E28 + index * 4 of the save image) into the current fields record
 * D_800AA044 (D_800A9FD4 + 0x70 in the code; func_800E2838_ovl1).
 */
void func_800E3534_ovl1(s32 arg0) {
    func_800E2838_ovl1(D_800F6134 + (arg0 * 4 + 0x6E28), D_800A9FD4 + 0x70);
}
