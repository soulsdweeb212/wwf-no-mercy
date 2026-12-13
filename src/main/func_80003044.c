#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80060B3C */
extern s32 D_80060B3C;
#endif

void func_80003044(void) {
    D_80060B3C = 0;
}
