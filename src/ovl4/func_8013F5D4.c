#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801382BC */
s32 func_801382BC();
#endif
s32 func_8013F5D4(u8 *arg0) {
    if (*(u16 *)(arg0 + 0x22) & 8) {
        if (func_801382BC() != 0) return 1;
    }
    return 0;
}
