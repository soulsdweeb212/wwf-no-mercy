#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80062C20, an address (u8 *) */
extern s32 D_80062C20;
#endif
extern s32 D_80062C24;

s32 func_80004CCC(void) {
    D_80062C20 = 0;
    D_80062C24 = 0;
    return 0;
}
