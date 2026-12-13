#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A1BC */
s32 func_8000A1BC(s32);
#endif
extern s32 D_8015319C;

void func_800DB698(void) {
    if (D_8015319C != 0) {
        func_8000A1BC(D_8015319C);
    }
}
