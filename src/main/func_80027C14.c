#include "common.h"

/* identical to func_80014310 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern void func_80027F38(u8 *);
extern s32 D_8008D2B4;
extern u32 D_800604C8;
extern u8 *D_800604D0;

typedef struct {
    u8 cmd;
    s32 data;
} Cmd;

/* Queue a type-0 audio command. */
void func_800142C4(s32 arg0);

/* Queue a type-1 audio command. */
void func_800142E8(s32 arg0);

/* Queue a type-2 audio command and latch the value. */
void func_80027C14(s32 arg0) {
    Cmd c;

    c.data = arg0;
    D_8008D2B4 = arg0;
    c.cmd = 2;
    func_80027F38(&c.cmd);
}

/* Return the s32 at +0x98 of the first voice record whose key (+0x60) matches arg0. */
