#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A1BC */
s32 func_8000A1BC(s32);
#endif
#ifdef TARGET_PC /* on PC, a pointer: it holds an address */
extern void *D_8015319C;
#else
extern s32 D_8015319C;
#endif

void func_800DB698(void) {
    if (D_8015319C != 0) {
        func_8000A1BC(D_8015319C);
    }
}
