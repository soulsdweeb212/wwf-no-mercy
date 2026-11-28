#include "common.h"

/* identical to func_80021A50 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern void *__osPiTable;
extern u8 D_80065128[];
extern u8 D_8006512C;
extern u8 D_8006512D;
extern u8 D_8006512E;
extern u8 D_8006512F;
extern u8 D_80065130;
extern u8 D_80065131;
extern u8 D_80065134;
extern u32 D_80065138;
extern u8 D_80070A98;

s32 __osDisableInt(void);
void __osRestoreInt(s32);
void func_80021F60(u8 *, s32);
void *memset(void *, s32, s32);

/* Registers arg0 as the active PI handle and returns the previous one. */
s32 func_8003D5F0(void **arg0) {
    s32 t;
    void *old;

    t = __osDisableInt();
    old = __osPiTable;
    __osPiTable = arg0;
    *arg0 = old;
    __osRestoreInt(t);
    return 0;
}

/* Lazily initializes the PI handle at D_80065128, registers it and returns it. */

/* Clears arg1 bytes at arg0. */

typedef struct {
    u8 b0, b1, b2, b3, b4, b5, b6, b7;
} Cmd8;
extern Cmd8 D_8006A260[];

/* Decodes D_80070A98 controller response records into the 4-byte status array:
 * writes the error nibble and, for good entries, the two payload bytes, and
 * returns the connected bitmask. */
