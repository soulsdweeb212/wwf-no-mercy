#include "common.h"

/* identical to func_8000333C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_80029CC4(s32);

/* Enable/disable audio output from whether arg0 is zero. */
void func_80003714(s32 arg0) {
    func_80029CC4((arg0 << 0x10) == 0);
}
