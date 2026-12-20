#include "common.h"

extern s32 D_800A4038[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80106450[4]; the other three are its entries 1 to 3 */
extern s32 D_80106450;
extern s32 D_80106454;
extern s32 D_80106458;
extern s32 D_8010645C;
#else
#define D_80106454 D_80106450[1]
#define D_80106458 D_80106450[2]
#define D_8010645C D_80106450[3]
#endif
extern u8 D_801257DC[];
extern s32 D_80125830[];
extern s32 D_80133B94;

/* func_801099A8_ovl2 - name: chooseEntrancePath()
 *
 * Finds the current wrestler's id D_800A4038[D_80133B94] among the first numbers of the six pairs of D_80125830 and
 * gives wrestler 0 the path D_801257DC[the pair's second number] (D_801257DC[0] when none matches); gives wrestler 2
 * the path 0x1E and wrestlers 1 and 3 the path -1 (inferred: none).
 */
void func_801099A8_ovl2(void) {
    s32 k = 0;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (D_800A4038[D_80133B94] == D_80125830[i * 2]) {
            k = D_80125830[i * 2 + 1];
            break;
        }
    }
#ifdef TARGET_PC
    /* PC: D_80106450 is the array's first entry (port_decls.h). */
    D_80106450[0] = D_801257DC[k];
#else
    D_80106450 = D_801257DC[k];
#endif
    D_80106458 = 0x1E;
    D_8010645C = D_80106454 = -1;
}
