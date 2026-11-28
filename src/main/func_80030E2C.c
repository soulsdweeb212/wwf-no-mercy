#include "common.h"

/* identical to func_8001D42C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct Nw2Node {
    struct Nw2Node *next;
} Nw2Node;

/* Unlinks node arg1 from the singly-linked list whose head pointer is *arg0. */
void func_8001CE40(Nw2Node **arg0, Nw2Node *arg1);

s32 func_80026B50(u32);

/* Translates a virtual address to its physical address: KSEG0/KSEG1 addresses
 * are masked, others go through the RCP mapper. */
u32 func_8001CE80(u32 arg0);

extern f64 D_8003B6D0;

/* Builds a pitch/volume envelope table: sets the count and initial pitch from
 * the input s16, clears the eight s16 slots, stores the base value at +0x18 and
 * fills slots 9..15 with successive powers of the ratio. */
void func_8001CEF0(u8 *arg0);

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
} NwAllocHdr;

void func_800329F0(void *, void *, void *, s32);
void *func_80033B90(void *, void *, NwAllocHdr *, s32, s32);
void func_80031D40(void);
void func_80032240(void);

/* Initializes the audio voice object arg0: installs the callbacks, allocates a
 * 0x50-byte work record from arg1 and sets all the counter/flag fields. */
void func_80030E2C(s32 *arg0, NwAllocHdr *arg1) {
    func_800329F0(arg0, func_80031D40, func_80032240, 4);
    *(s32 *)((u8 *)arg0 + 0x14) = (s32)func_80033B90(NULL, NULL, arg1, 1, 0x50);
    *(s32 *)((u8 *)arg0 + 0x38) = 1;
    *(s32 *)((u8 *)arg0 + 0x48) = 0;
    *(s16 *)((u8 *)arg0 + 0x1A) = 1;
    *(s16 *)((u8 *)arg0 + 0x28) = 1;
    *(s16 *)((u8 *)arg0 + 0x2E) = 1;
    *(s16 *)((u8 *)arg0 + 0x1C) = 1;
    *(s16 *)((u8 *)arg0 + 0x1E) = 1;
    *(s16 *)((u8 *)arg0 + 0x20) = 0;
    *(s16 *)((u8 *)arg0 + 0x22) = 0;
    *(s16 *)((u8 *)arg0 + 0x26) = 1;
    *(s16 *)((u8 *)arg0 + 0x24) = 0;
    *(s16 *)((u8 *)arg0 + 0x26) = 1;
    *(s16 *)((u8 *)arg0 + 0x24) = 0;
    *(s32 *)((u8 *)arg0 + 0x30) = 0;
    *(s32 *)((u8 *)arg0 + 0x34) = 0;
    *(s16 *)((u8 *)arg0 + 0x18) = 0;
    *(s32 *)((u8 *)arg0 + 0x3C) = 0;
    *(s32 *)((u8 *)arg0 + 0x40) = 0;
    *(s32 *)((u8 *)arg0 + 0x44) = 0;
}
