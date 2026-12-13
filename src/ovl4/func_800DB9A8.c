#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A1BC */
s32 func_8000A1BC(s32);
#endif
extern s32 D_801531AC;

void func_800DB9A8(void) {
    if (D_801531AC != 0) {
        func_8000A1BC(D_801531AC);
    }
}
