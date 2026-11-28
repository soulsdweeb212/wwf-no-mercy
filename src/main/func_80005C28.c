#include "common.h"

/* identical to func_80004290 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_80034590(s32 *);
extern s32 D_80063368;
extern s8 D_8006353A;

/* Read the controllers using the D_80063368 work area as the message queue,
 * then clear the D_8006353A input flag. */
void func_80005C28(void) {
    func_80034590(&D_80063368);
    D_8006353A = 0;
}
