#include "common.h"

typedef struct Slot {
    s32 unk0;
    s32 unk4;
    char pad8[0x14];
} Slot;                                 /* 0x1C */

extern Slot *D_80091C84;

/* counts the free entries: those without unk4, or without unk0 when kind is 0 */
s32 func_8000A638(s32 kind) {
    s32 n0;
    s32 n4;
    s32 i;
    s32 n;
    Slot *slot;

    n0 = 0;
    n4 = 0;
    i = 0;
    slot = D_80091C84;
    do {
        s32 unk4 = slot->unk4;
        s32 unk0 = slot->unk0;

        i++;
        slot++;
        n4 += unk4 == 0;
        n0 += unk0 == 0;
    } while (i < 0x80);
    n = n4;
    if (kind == 0) {
        n = n0;
    }
    return n;
}
