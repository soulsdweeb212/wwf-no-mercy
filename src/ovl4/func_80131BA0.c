#include "common.h"

extern u32 D_80162A7C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
extern void func_8012EE14(s32, s32, s32);
#endif

s32 func_80131BA0(void) {
    if (D_80162A7C & 2) return 1;
    return 0;
}

