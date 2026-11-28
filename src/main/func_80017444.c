#include "common.h"

/* identical to func_8000DF78 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_80003734();
s32 func_80027778(s32, s32);

/* When the current track is nonzero, release audio resource arg0 at level 2. */
void func_80017444(s32 arg0) {
    if ((func_80003734() << 0x10) != 0) {
        func_80027778(arg0, 2);
    }
}
