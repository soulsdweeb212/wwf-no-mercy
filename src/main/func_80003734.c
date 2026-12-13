#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8002782C */
s32 func_8002782C();
#endif

#ifdef TARGET_PC
/* PC: on the N64 the function passes its caller's first argument on in a0, which it never writes; the PC names it. */
s32 func_80003734(s32 arg0) {
    return func_8002782C(arg0) > 0;
}
#else
s32 func_80003734(void) {
    return func_8002782C() > 0;
}
#endif
