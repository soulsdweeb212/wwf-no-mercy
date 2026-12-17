#include "common.h"

/* identical to func_8000DF78 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifdef TARGET_PC
/* PC: the type of func_80003734's definition, which passes one parameter on. */
s32 func_80003734(s32 arg0);
#else
s32 func_80003734();
#endif
s32 func_80027778(s32, s32);

/* When the current track is nonzero, release audio resource arg0 at level 2. */
#ifdef TARGET_PC
/* PC: the N64 calls func_80003734 with no argument, and arg0 is still in a0 at the jal (nothing writes a0 before
 * it): the PC passes it. */
void func_80017444(s32 arg0) {
    if ((func_80003734(arg0) << 0x10) != 0) {
        func_80027778(arg0, 2);
    }
}
#else
void func_80017444(s32 arg0) {
    if ((func_80003734() << 0x10) != 0) {
        func_80027778(arg0, 2);
    }
}
#endif
