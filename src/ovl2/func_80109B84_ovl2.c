#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80106438[4]; the other three are its entries 1 to 3 */
extern s32 D_80106438;
extern s32 D_8010643C;
extern s32 D_80106440;
extern s32 D_80106444;
#else
#define D_8010643C D_80106438[1]
#define D_80106440 D_80106438[2]
#define D_80106444 D_80106438[3]
#endif

/* func_80109B84_ovl2 - name: clearStartPlaces()
 *
 * Sets the four words D_80106438 to D_80106444, one per wrestler, to -1 (inferred: the wrestlers' start places,
 * none).
 *
 * Worth knowing:
 *   - Its callers in func_80109F88_ovl2 pass an argument that it does not read.
 */
void func_80109B84_ovl2(void) {
#ifdef TARGET_PC
    /* PC: D_80106438 is the array's first entry. */
    D_80106438[0] = -1;
#else
    D_80106438 = -1;
#endif
    D_8010643C = -1;
    D_80106440 = -1;
    D_80106444 = -1;
}
