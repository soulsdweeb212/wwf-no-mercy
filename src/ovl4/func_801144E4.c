#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C, D_8016B344 and D_8016B57C */
s32 func_8000093C(s32);
extern s32 D_8016B344;
extern s32 D_8016B57C;
#endif

void func_801144E4(void) {
    func_8000093C(D_8016B57C);
    func_8000093C(D_8016B344);
}
