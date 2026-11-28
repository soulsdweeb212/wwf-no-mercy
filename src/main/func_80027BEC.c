#include "common.h"

/* identical to func_800142E8 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern void func_80027F38(u8 *);
extern s32 D_800604FC;
extern u32 D_800604C8;
extern u8 *D_800604D0;

typedef struct {
    u8 cmd;
    s32 data;
} Cmd;

/* Enqueues a type-0 audio message with arg0 as the sound id. */
void func_800142C4(s32 arg0);

/* Enqueues a type-1 audio message with arg0 as the sound id. */
void func_80027BEC(s32 arg0) {
    Cmd c;

    c.data = arg0;
    c.cmd = 1;
    func_80027F38(&c.cmd);
}

/* Enqueues a type-2 audio message and records arg0 as the pending sound. */

/* Returns the +0x98 value of the voice whose key matches arg0, or 0. */
