#include "common.h"

/* identical to func_80020D4C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_8003E2D0();
s32 func_8003E300(s32);

/* Wait for the RDP to become idle, then acknowledge its interrupt (0x125). */
void func_800371EC(void) {
    do {

    } while (func_8003E2D0() != 0);
    func_8003E300(0x125);
}
