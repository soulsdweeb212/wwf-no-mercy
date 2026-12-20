#include "common.h"

extern s32 D_80106438;
extern s32 D_8010643C;
extern s32 D_80106440;
extern s32 D_80106444;

/* func_80109B84_ovl2 - name: clearStartPlaces()
 *
 * Sets the four words D_80106438 to D_80106444, one per wrestler, to -1 (inferred: the wrestlers' start places,
 * none).
 *
 * Worth knowing:
 *   - Its callers in func_80109F88_ovl2 pass an argument that it does not read.
 */
void func_80109B84_ovl2(void) {
    D_80106438 = -1;
    D_8010643C = -1;
    D_80106440 = -1;
    D_80106444 = -1;
}
