#include "common.h"

/* identical to func_800219B0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct {
    u8 b0, b1, b2, b3, b4, b5, b6, b7;
} Cmd8;

extern Cmd8 D_8006A260[];
extern u8 D_80070A98;
extern u8 D_8007BD30;
extern Cmd8 D_8007DFD0[];
extern s32 D_8007E00C;
extern s32 D_80053420;

s32 func_8003D230(void);
s32 func_80036B90(s32, void *, s32);
s32 func_80036E00(s32, void *, s32);

/* Decodes D_80070A98 controller response records into the 4-byte status array:
 * writes the error nibble and, for good entries, the two payload bytes, and
 * returns the connected bitmask. */
void func_800213CC(u8 *arg0, s16 *arg1);

/* Builds the read/rumble command buffer D_8007DFD0 from arg0's type byte and a
 * 0xFE terminator. */
void func_8002184C(u8 arg0);

/* Sends the controller command arg1 (of type arg2, channel arg0) to the
 * controller queue. Returns -1 when the controller system is unavailable. */
s32 func_8002EDA0(s32 arg0, u8 *arg1, s32 arg2) {
    if (D_80053420 == 0) {
        return -1;
    }
    *(s32 *)(arg1 + 0x14) = arg0;
    if (arg2 == 0) {
        *(s16 *)arg1 = 0xF;
    } else {
        *(s16 *)arg1 = 0x10;
    }
    if (arg1[2] != 1) {
        return func_80036E00(func_8003D230(), arg1, 0);
    }
    return func_80036B90(func_8003D230(), arg1, 0);
}
