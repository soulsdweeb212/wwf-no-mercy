#include "common.h"

/* identical to func_8001CE40 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct Nw2Node {
    struct Nw2Node *next;
} Nw2Node;

/* Unlinks node arg1 from the singly-linked list whose head pointer is *arg0. */
void func_80037800(Nw2Node **arg0, Nw2Node *arg1) {
    Nw2Node **pp;
    Nw2Node *v;

    pp = arg0;
    v = *pp;
    if (v != NULL) {
        do {
            if (v == arg1) {
                *pp = v->next;
                return;
            }
            pp = (Nw2Node **)v;
            v = *pp;
        } while (v != NULL);
    }
}

s32 func_80026B50(u32);

/* Translates a virtual address to its physical address: KSEG0/KSEG1 addresses
 * are masked, others go through the RCP mapper. */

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
