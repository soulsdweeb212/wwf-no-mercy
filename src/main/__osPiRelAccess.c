#include "common.h"

/* Originally func_8002F440 (its address name in decompdecomp's split assembly); the name __osPiRelAccess comes from decompdecomp's symbol list. */

/* identical to func_800277B0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_80036E00(void *, s32, s32);
extern s32 D_800A4020;

/* Post a zero message to the D_800A4020 message queue without waiting. */
void __osPiRelAccess(void) {
    func_80036E00(&D_800A4020, 0, 0);
}
