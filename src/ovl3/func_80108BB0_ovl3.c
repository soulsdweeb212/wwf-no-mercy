#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C, D_80155624, D_80155628, D_8015562C and D_80155638 */
s32 func_8000093C(s32);
extern s32 D_80155624;
extern s32 D_80155628;
extern s32 D_8015562C;
extern s32 D_80155638;
#endif

/* func_80108BB0_ovl3 - name: menusFree()
 *
 * Frees the four heap blocks that func_80108B10_ovl3 allocated (func_8000093C): the vertices, the display lists, the
 * entry records and the draw nodes. Overlay 3's second entry calls it.
 */
void func_80108BB0_ovl3(void) {
    func_8000093C(D_80155638);
    func_8000093C(D_8015562C);
    func_8000093C(D_80155624);
    func_8000093C(D_80155628);
}
