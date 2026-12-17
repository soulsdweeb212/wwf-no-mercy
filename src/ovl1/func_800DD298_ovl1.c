#include "common.h"

s32 func_8000093C(s32);
extern s32 D_8010581C;
extern s32 D_80106490;

/* func_800DD298_ovl1 - name: menuPagesFree()
 *
 * Frees the two blocks that func_800DD1EC_ovl1 allocated.
 */
void func_800DD298_ovl1(void) {
    func_8000093C(D_8010581C);
    func_8000093C(D_80106490);
}
