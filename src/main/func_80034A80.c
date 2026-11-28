#include "common.h"

/* identical to func_80021540 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_800A10E4;
extern u8 D_800A8758;
extern u8 D_800A10E4;
extern u8 D_800A8758;
extern s32 D_8006A298;
extern s32 D_8006A29C;

typedef struct {
    u8 b0, b1, b2, b3, b4, b5, b6, b7;
} Cmd8;
extern Cmd8 D_8006A260[];

extern void func_80037394(void);
extern void func_80037400(void);
extern s32 func_80024640(s32, s32);
extern s32 readControllerPakId(void *);
extern s32 osPfsChecker(void *);

/* Decodes D_800A10E4 controller response records into the 4-byte status array:
 * writes the error nibble and, for good entries, the two payload bytes, and
 * returns the connected bitmask. */
void func_800213CC(u8 *arg0, s16 *arg1);

/* Clears the 15 command words, then fills the D_8006A260 command buffer with
 * arg0's type record and a 0xFE terminator. */
void func_80021480(s32 arg0);

/* Sets the active controller count (clamped to 4) and re-arms the Pak status. */
s32 func_80034A80(s32 arg0) {
    func_80037394();
    if ((u8)arg0 >= 5) {
        D_800A10E4 = 4;
    } else {
        D_800A10E4 = (u8)arg0;
    }
    D_800A8758 = 0xFE;
    func_80037400();
    return 0;
}

/* Initializes a Controller Pak handle arg1 for channel arg0: records the channel
 * and query id, reads the Pak id and runs the file-system checker. Returns the
 * first error encountered. */
