#include "common.h"

/* identical to func_80000580 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80000D38 */
void func_80000D38(void *, s32, s32);
#endif
extern s32 D_80057188;

/* Push a message (arg0, arg1) onto the event list at D_80057188. */
void func_80000590(s32 arg0, s32 arg1) {
    func_80000D38(&D_80057188, arg0, arg1);
}
