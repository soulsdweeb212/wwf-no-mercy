#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8002782C */
s32 func_8002782C();
#endif

s32 func_80003734(void) {
    return func_8002782C() > 0;
}
