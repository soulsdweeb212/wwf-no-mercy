#include "common.h"

/* identical to func_800209E0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_80030994(s32, s32, s32);
s32 func_80032B50(s32, s32, s32);
s32 func_800331A4(s32, s32, s32);

/* Sets up the audio stream for channel arg1: initializes the 0x4C-byte stream
 * record at arg0->f34 + arg1*0x4C, starts it and routes it through the mixer.
 * Returns the stream record address. */
s32 func_80034270(void *arg0, s16 arg1, s32 arg2, s32 arg3) {
    s32 rec;
    s32 off;

    off = arg1 * 0x4C;
    func_80030994(*(s32 *)((u8 *)arg0 + 0x34) + off + 0x20, arg2, arg3);
    rec = *(s32 *)((u8 *)arg0 + 0x34) + off;
    func_800331A4(rec + 0x20, 1, rec);
    func_80032B50(*(s32 *)((u8 *)arg0 + 0x30), 2, *(s32 *)((u8 *)arg0 + 0x34) + off + 0x20);
    return *(s32 *)((u8 *)arg0 + 0x34) + off + 0x20;
}
