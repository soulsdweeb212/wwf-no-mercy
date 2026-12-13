#include "common.h"

/* identical to func_800005D0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80000F8C and func_80036E00 */
s32 func_80000F8C();
s32 func_80036E00(s32, s32, s32);
#endif

/* Send message arg0 (blocking) to the current event queue. */
void func_800005E0(s32 arg0) {
    func_80036E00(func_80000F8C(), arg0, 1);
}
