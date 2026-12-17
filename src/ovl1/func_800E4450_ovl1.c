#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
void *func_800007D4(s32);
#endif
void func_800E450C_ovl1(void *);
extern void *D_800F612C;
extern u8 *D_800F6130;

/* func_800E4450_ovl1 - name: allocTables612C()
 *
 * Allocates D_800F612C (0x3FC bytes) and D_800F6130 (0x66 bytes) the first time, and fills D_800F6130 with 0 to
 * 0x65. func_800E44C0_ovl1 frees them.
 */
void func_800E4450_ovl1(void) {
    s32 i;

    if (D_800F612C == NULL) {
        D_800F612C = func_800007D4(0x3FC);
        D_800F6130 = func_800007D4(0x66);
    }
    func_800E450C_ovl1(D_800F612C);
    for (i = 0; i < 0x66; i++) {
        D_800F6130[i] = i;
    }
}
