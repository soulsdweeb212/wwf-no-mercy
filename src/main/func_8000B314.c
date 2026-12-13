#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C, D_80047E90 and D_80047E94 */
s32 func_8000093C(s32);
extern s32 D_80047E90;
extern s32 D_80047E94;
#endif

void func_8000B314(void) {
    func_8000093C(D_80047E94);
    D_80047E94 = 0;
    func_8000093C(D_80047E90);
    D_80047E90 = 0;
}
