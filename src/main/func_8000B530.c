#include "common.h"

/* identical to func_8002AD04 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct {
    u8 **items;
    u16 count;
    u16 pad;
} Tbl;

extern Tbl D_8003A4F8[];
extern u8 D_8003A59C[];

extern s32 func_8000AE78(s32);
extern s32 func_8000B4B8(s32, s32);

/* Resolves the entry for id a and writes its variant-b record. */
void func_8000B530(s32 a, s32 b) {
    func_8000B4B8(func_8000AE78(a), b);
}

/* Returns the variant-b record address (0x19 bytes in) for id a. */
s32 func_8002AD34(s32 a, s32 b) {
    return func_8000B4B8(func_8000AE78(a), b) + 0x19;
}
