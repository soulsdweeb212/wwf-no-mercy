#include "common.h"

/* identical to func_8000424C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_80036CD0(s32 *, s32, s32);
extern s32 D_80063368;
extern s8 D_8006353A;

/* Wait on the message queue D_80063368, then set the ready flag and return the
 * queue. */
s32 *func_80005BE4(void) {
    func_80036CD0(&D_80063368, 0, 1);
    D_8006353A = 1;
    return &D_80063368;
}
