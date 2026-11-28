#include "common.h"

/* identical to func_80008678 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_8000093C(s32);
extern s32 D_8006A224;

/* Release the shared record table and clear the pointer. */
void func_80011BAC(void) {
    func_8000093C(D_8006A224);
    D_8006A224 = 0;
}
