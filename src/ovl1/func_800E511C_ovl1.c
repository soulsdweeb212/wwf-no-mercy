#include "common.h"

s32 func_8000093C(s32);                            /* extern */
extern s32 D_800F613C;

/* func_800E511C_ovl1 - name: pakFreeFileList()
 *
 * Frees the Controller Pak's file list D_800F613C (pakListFiles, func_800E4F80_ovl1).
 */
void func_800E511C_ovl1(void) {
    if (D_800F613C != 0) {
        func_8000093C(D_800F613C);
        D_800F613C = 0;
    }
}
