#include "common.h"

/* identical to func_800005AC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void func_80000DB0(void *, s32);
extern s32 D_80057188;

/* func_800005BC: removes the client arg0 from the scheduler D_80057188 (osScRemoveClient). Suggested name:
 * removeSchedulerClient(client). func_80000590 adds one. */
void func_800005BC(s32 arg0) {
    func_80000DB0(&D_80057188, arg0);
}
