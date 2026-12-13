#include "common.h"

/* identical to func_80008678 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C */
s32 func_8000093C(s32);
#endif
#ifdef TARGET_PC
/* PC: D_8006A224 is the address of a heap block (func_80011B68), an s32 on the N64. */
extern u8 *D_8006A224;
#else
extern s32 D_8006A224;
#endif

/* Release the shared record table and clear the pointer. */
void func_80011BAC(void) {
    func_8000093C(D_8006A224);
    D_8006A224 = 0;
}
