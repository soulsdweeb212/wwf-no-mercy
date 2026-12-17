#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C, D_8010581C and D_80106490 */
s32 func_8000093C(s32);
extern s32 D_8010581C;
extern s32 D_80106490;
#endif

void func_800DD298_ovl1(void) {
    func_8000093C(D_8010581C);
    func_8000093C(D_80106490);
}
