#include "common.h"

/* identical to func_8001CE80 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct Nw2Node {
    struct Nw2Node *next;
} Nw2Node;

/* Unlinks node arg1 from the singly-linked list whose head pointer is *arg0. */
void func_8001CE40(Nw2Node **arg0, Nw2Node *arg1);

s32 func_80037D70(u32);

/* Translates a virtual address to its physical address: KSEG0/KSEG1 addresses
 * are masked, others go through the RCP mapper. */
u32 func_80034AE0(u32 arg0) {
    if (arg0 >= 0x80000000 && arg0 < 0xA0000000)
        return arg0 & 0x1FFFFFFF;
    if (arg0 >= 0xA0000000 && arg0 < 0xC0000000)
        return arg0 & 0x1FFFFFFF;
    return func_80037D70(arg0);
}

extern f64 D_8003B6D0;

/* Builds a pitch/volume envelope table: sets the count and initial pitch from
 * the input s16, clears the eight s16 slots, stores the base value at +0x18 and
 * fills slots 9..15 with successive powers of the ratio. */

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
} NwAllocHdr;

void func_8001F070(void *, void *, void *, s32);
void *func_800202B0(void *, void *, NwAllocHdr *, s32, s32);
void func_8001E340(void);
void func_8001E88C(void);

/* Initializes the audio voice object arg0: installs the callbacks, allocates a
 * 0x50-byte work record from arg1 and sets all the counter/flag fields. */
