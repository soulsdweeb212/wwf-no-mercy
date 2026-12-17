#include "common.h"

s32 func_8000093C(s32);
extern s32 D_80106128;

/* func_800E5D50_ovl1 - name: freeMenuWrestlers()
 *
 * Frees the block of the four menu wrestlers that func_800E5C30_ovl1 allocated (D_80106128).
 */
void func_800E5D50_ovl1(void) {
    func_8000093C(D_80106128);
}
