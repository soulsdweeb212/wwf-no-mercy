#include "common.h"

/* identical to func_800112BC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, the code uses D_80084000's unk18 fields, which D_80084018 names */
extern u8 D_80084018[];
#endif

/* Mark the four 0xDC-byte records starting at D_80084018: nonzero argument clears
 * bit 0x80 (record in use), zero sets it (record free). */
void func_8002312C(s32 enable) {
#ifdef TARGET_PC
    s32 i;

    if ((s16)enable) {
        for (i = 0; i < 4; i++) {
            D_80084000[i].unk18 &= 0x7F;
        }
    } else {
        for (i = 0; i < 4; i++) {
            D_80084000[i].unk18 |= 0x80;
        }
    }
#else
    u8 *p;
    s32 i;

    if ((s16)enable) {
        p = D_80084018;
        i = 0;
        do {
            i++;
            *p &= 0x7F;
            p += 0xDC;
        } while (i < 4);
    } else {
        p = D_80084018;
        i = 0;
        do {
            i++;
            *p |= 0x80;
            p += 0xDC;
        } while (i < 4);
    }
#endif
}

extern u8 D_80059D90[];

void releaseHeapBlock(s32);

/* Free the two heap blocks (+0xC and +0x10) of each of the four 0xDC-byte records
 * starting at D_80059D90, and clear the pointers. */
