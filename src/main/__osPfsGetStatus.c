#include "common.h"

/* Originally func_8003B230 (its address name in decompdecomp's split assembly); the name __osPfsGetStatus comes from decompdecomp's symbol list. */

/* identical to func_80024640 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_80054AD4;
extern u8 D_800A9C30[];
void func_8003B320(s32, s32);
s32 func_80037290(s32, void *);
s32 func_80036CD0(void *, void *, s32);
void func_8003B3B4(s32, void *);

/* Probe the controller pak on channel arg1: set the probe id, issue the
 * identify commands, read back the status, and classify it -- 2 for a rumble
 * pak, 1 for an unrecognised/absent pak, 4 for a pak with bit 2 set, otherwise
 * the raw command result. */
s32 __osPfsGetStatus(void *arg0, s32 arg1) {
    struct { u16 buttons; u8 status; u8 rest[3]; } status;
    s32 message;
    s32 result;
    D_80054AD4 = 0xFA;
    func_8003B320(arg1, 0);
    func_80037290(1, D_800A9C30);
    func_80036CD0(arg0, &message, 1);
    result = func_80037290(0, D_800A9C30);
    func_80036CD0(arg0, &message, 1);
    func_8003B3B4(arg1, &status);
    if ((status.status & 1) && (status.status & 2)) return 2;
    if ((*(u16 *)&status.status & 0x1FF) != 0x100) return 1;
    if (status.status & 4) return 4;
    return result;
}
