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
void func_80004EE8(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800082A8 */
void func_800082A8(u16, u8, Packed *, s32 *);
#endif
extern S800A3E48 D_800A3E48;
extern u8 D_800F5E48[];
extern u8 *D_800F6134;

/* func_800E37D4_ovl1 - name: packItems7018()
 *
 * The other way of unpackItems7018 (func_800E3664_ovl1), then saves the image (func_80004EE8).
 */
void func_800E37D4_ovl1(void) {
    Src *src = D_800A3E48.unk68;
    Dst *dst = (Dst *)(D_800F6134 + 0x7018);
    Packed *p;
    Item *q;
    s32 bit;
    s32 i;
    s32 j;

    bzero(dst, 0x10A);
    for (i = 0; i < 7; i++, src++, dst++) {
        p = dst->unk0;
        q = src->unk0;
        dst->unk24 = src->unk30 & 0x7F;
        for (j = 0; j < 6; j++, q++, p++) {
            p->unk4 = q->unk0;
            p->unk5 = q->unk0 >> 8;
            bit = 0;
            func_800082A8(q->unk2, D_800F5E48[0], p, &bit);
            func_800082A8(q->unk4, D_800F5E48[1], p, &bit);
            func_800082A8(q->unk3, D_800F5E48[2], p, &bit);
            func_800082A8(q->unk5, D_800F5E48[3], p, &bit);
            func_800082A8(q->unk6, D_800F5E48[4], p, &bit);
        }
    }
    func_80004EE8();
}
