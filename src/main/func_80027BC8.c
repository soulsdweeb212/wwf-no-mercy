#include "common.h"

/* identical to func_800142C4 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern void func_80027F38(u8 *);
extern s32 D_800604FC;
extern u32 D_800604C8;
extern u8 *D_800604D0;

typedef struct {
    u8 cmd;
    s32 data;
} Cmd;

/* Queue a type-0 audio command. */
void func_80027BC8(s32 arg0) {
    Cmd c;

    c.data = arg0;
    c.cmd = 0;
    func_80027F38(&c.cmd);
}

/* Queue a type-1 audio command. */

/* Queue a type-2 audio command and latch the value. */

/* Return the s32 at +0x98 of the first voice record whose key (+0x60) matches arg0. */
