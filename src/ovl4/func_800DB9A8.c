#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A1BC */
s32 func_8000A1BC(s32);
#endif
#ifdef TARGET_PC /* on PC, a pointer: it holds an address */
extern void *D_801531AC;
#else
extern s32 D_801531AC;
#endif

void func_800DB9A8(void) {
    if (D_801531AC != 0) {
        func_8000A1BC(D_801531AC);
    }
}
