#include "common.h"

/* identical to func_8000DF78 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_80003734();
s32 func_80027778(s32, s32);

/* func_80017444 - name: stopSound(handle)
 *
 * When the sound handle still plays (func_80003734), stops it over 2 frames (func_80027778).
 *
 * Worth knowing:
 *   - func_80003734 is called with no argument: handle reaches it, and through it func_8002782C, unchanged in a0.
 *     func_8002782C counts the channels the handle owns and func_80027778 stops them (inferred: libmus's
 *     MusHandleAsk and MusHandleStop).
 */
void func_80017444(s32 arg0) {
    if ((func_80003734() << 0x10) != 0) {
        func_80027778(arg0, 2);
    }
}
