#include "common.h"

/* identical to func_80008678 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C */
s32 func_8000093C(s32);
#endif
extern s32 D_8006A224;

/* Release the shared record table and clear the pointer. */
void func_80011BAC(void) {
    func_8000093C(D_8006A224);
    D_8006A224 = 0;
}
