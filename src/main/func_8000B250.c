#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C and D_80047EA4 */
s32 func_8000093C(s32);
extern s32 D_80047EA4;
#endif

void func_8000B250(void) {
    if (D_80047EA4 != 0) {
        func_8000093C(D_80047EA4);
        D_80047EA4 = 0;
    }
}
