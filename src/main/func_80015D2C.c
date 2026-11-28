#include "common.h"

/* identical to func_8000DE40 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s16 D_80047EB0;

/* Set the grayscale-conversion flag from whether arg0 is zero. */
void func_80015D2C(s32 arg0) {
    if ((arg0 << 0x10) == 0) {
        D_80047EB0 = 1;
        return;
    }
    D_80047EB0 = 0;
}
