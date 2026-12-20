#include "common.h"

#ifdef TARGET_PC
/* PC: the groups at D_800A3E48 + 0x68 are port_decls.h's SavedPairGroup records; D_800A3E48 stays one variable. */
typedef SavedPair Item;
typedef SavedPairGroup Src;
#else
typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
} Item;

typedef struct {
    Item unk0[6];
    u16 unk30;
    u16 unk32;
} Src;
#endif

typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
} Packed;

typedef struct {
    Packed unk0[6];
    u8 unk24;
    u8 unk25;
} Dst;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} S800A3E48;

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008350 */
u16 func_80008350(u8, Packed *, s32 *);
#endif
s32 func_800E35E4_ovl1(s32);
extern S800A3E48 D_800A3E48;
extern u8 D_800F5E48[];
extern u8 *D_800F6134;

/* func_800E3664_ovl1 - name: unpackItems7018()
 *
 * Unpacks 7 groups of 6 items from +0x7018 of the save image (0x26 bytes a group) into D_800A3EB0 (D_800A3E48 + 0x68
 * in the code; 0x34 bytes a group): each item's 16-bit number from its bytes 4 and 5, and five fields of the bit
 * stream in its first 4 bytes (widths in D_800F5E48); each group's byte 0x24 (7 bits) and a flag from
 * func_800E35E4_ovl1.
 *
 * Worth knowing:
 *   - Each item holds a pair of wrestlers (inferred: setPairPick, func_800E665C_ovl1, writes a pair's two wrestlers
 *     and their costumes into a group's first item).
 */
void func_800E3664_ovl1(void) {
    Src *src = D_800A3E48.unk68;
    Dst *dst = (Dst *)(D_800F6134 + 0x7018);
    Packed *p;
    Item *q;
    s32 bit;
    s32 i;
    s32 j;

    bzero(src, 0x16C);
    for (i = 0; i < 7; i++, src++, dst++) {
        src->unk30 = dst->unk24 & 0x7F;
        src->unk32 = func_800E35E4_ovl1(i);
        p = dst->unk0;
        q = src->unk0;
        for (j = 0; j < 6; j++, q++, p++) {
            q->unk0 = p->unk4 | (p->unk5 << 8);
            bit = 0;
            q->unk2 = func_80008350(D_800F5E48[0], p, &bit);
            q->unk4 = func_80008350(D_800F5E48[1], p, &bit);
            q->unk3 = func_80008350(D_800F5E48[2], p, &bit);
            q->unk5 = func_80008350(D_800F5E48[3], p, &bit);
            q->unk6 = func_80008350(D_800F5E48[4], p, &bit);
        }
    }
}
