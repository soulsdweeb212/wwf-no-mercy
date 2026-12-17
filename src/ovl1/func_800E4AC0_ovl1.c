#include "common.h"

s32 func_8000093C(s32);
s32 func_800E511C_ovl1();
extern s32 D_800457B0;

/* func_800E4AC0_ovl1 - name: freeSave()
 *
 * Frees the save's heap block (D_800457B0) and the Controller Pak's file list (func_800E511C_ovl1).
 */
void func_800E4AC0_ovl1(void) {
    func_8000093C(D_800457B0);
    D_800457B0 = 0;
    func_800E511C_ovl1();
}
