#include "common.h"

/* identical to func_800005AC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void func_80000DB0(void *, s32);
extern s32 D_80057188;

/* Remove message arg0 from the event list at D_80057188. */
void func_800005BC(s32 arg0) {
    func_80000DB0(&D_80057188, arg0);
}
