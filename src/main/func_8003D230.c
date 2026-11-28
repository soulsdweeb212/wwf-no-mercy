#include "common.h"

/* identical to func_80027950 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s32 D_80053420;
extern s32 D_80053428;

/* Returns the active controller/Pak queue handle, or 0 when uninitialized. */
s32 func_8003D230(void) {
    switch (D_80053420) {
    case 0:
        return 0;
    default:
        return D_80053428;
    }
}
