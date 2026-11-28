#include "common.h"

/* identical to func_80017F18 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern void *D_80053740;

/* Pop and return a command packet from the free list at D_80053740+0x2C. */
s32 *func_8003409C(void) {
    s32 *pkt;
    s32 *ret;

    pkt = *(s32 **)((u8 *)D_80053740 + 0x2C);
    ret = NULL;
    if (pkt != NULL) {
        ret = pkt;
        *(s32 **)((u8 *)D_80053740 + 0x2C) = (s32 *) *ret;
        *ret = NULL;
    }
    return ret;
}
