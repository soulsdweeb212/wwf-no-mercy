#include "common.h"

typedef struct {
    s32 unk0, unk4, unk8, unkC;
} V;

typedef struct {
    u8 unk0;
    u8 unk1;
} Pair;

typedef struct {
    u8 pad0[0x43];
    u8 unk43;
    Pair unk44[5];
    u8 unk4E;
    u8 unk4F;
    u8 unk50[16];
} Rec;

typedef struct {
    s16 id;
    s16 unk2;
    s16 unk4;
} Slot;

typedef struct {
    u8 pad0[0x2AF];
    u8 unk2AF[0x69];
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x6F8]; /* N64 +0x000 */
    Man *unk4BC;    /* N64 +0x4BC */
} Scene;
_Static_assert(offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x4BC];
    Man *unk4BC;
} Scene;
#endif

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800007D4, func_80003C94 and func_80005EFC. */
void func_8000093C(void *);
void func_80005EC0(Slot *, u8 *, s16 *, u8 *);
#else
void *func_800007D4(s32);
void func_8000093C(void *);
V func_80003C94(u16, u8 *);
void func_80005EC0(Slot *, u8 *, s16 *, u8 *);
void func_80005EFC(u8 *, Slot *, u8 *, s16 *);
#endif
u8 *func_8000B530(s32 id, s32 costume);
u8 *func_8000B5E8(s32 id);
s32 func_80036110(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9A10_ovl1 */
void func_800D9A10_ovl1(s32);
#endif
void func_800E31C4_ovl1(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801084CC_ovl5 (group A's section): an Ovl5Resource * */
u8 *func_801084CC_ovl5(s16 id);
#endif
void func_80106AEC_ovl5(u8 *);
void func_80106FFC_ovl5(s32, u8 *);
extern u16 D_80147A4C[][8];

/* Makes edit record 0xC00 (4 costumes, parameters, moves) from the record arg0 of slot arg1. */
void func_801366E4_ovl5(Rec *arg0, s8 arg1, Scene *arg2) {
    s32 i, j, k;
    u8 n;
    s32 best, count;
    s8 a, b;
    s32 id, hi, hi2, lo, val;
    s16 slot;
    u8 *q;
    Slot *slots;
    s16 *w;
#ifdef TARGET_PC
    /* PC: func_801084CC_ovl5 returns the resource record (port_decls.h, group A's section). */
    Ovl5Resource *file;
#else
    u8 *file;
#endif
    u8 *p;

    slots = func_800007D4(0x124 * sizeof(Slot));
    w = func_800007D4(0x6E);
    file = func_801084CC_ovl5(0x49B4);
    p = func_8000B5E8(0xC00);
    for (i = 0; i < 4; i++) {
        func_80106FFC_ovl5(arg1, func_8000B530(0xC00, i));
    }
    best = 0;
    for (i = 0; i < 5; i++) {
        if (best < arg0->unk44[i].unk0) {
            best = arg0->unk44[i].unk0;
        }
    }
    count = 0;
    for (i = 0; i < 5; i++) {
        count += best == arg0->unk44[i].unk0;
    }
    for (i = 0; i < 5; i++) {
        if (best == arg0->unk44[i].unk0) {
            if (func_80036110() % count == 0) {
                break;
            }
            count--;
        }
    }
    a = i;
    best = 0;
    for (i = 0; i < 5; i++) {
        if (best < arg0->unk44[i].unk1) {
            best = arg0->unk44[i].unk1;
        }
    }
    count = 0;
    for (i = 0; i < 5; i++) {
        count += best == arg0->unk44[i].unk1;
    }
    for (i = 0; i < 5; i++) {
        if (best == arg0->unk44[i].unk1) {
            if (func_80036110() % count == 0) {
                break;
            }
            count--;
        }
    }
    b = i;
    func_80003C94(b + (a * 5 + 0x2A6), p);
    func_80003C94(b + (a * 5 + 0x28D), p + 0xB8);
    func_80005EFC(p, slots, p + 0xB8, w);
    for (i = 0; i < 5; i++) {
        k = i + 0x15;
        w[k] = arg0->unk44[i].unk0 / 10;
        if (w[k] < 2) {
            w[k] = 1;
        }
        if (w[k] >= 5) {
            w[k] = 5;
        }
        k = i + 0x1A;
        w[k] = arg0->unk44[i].unk1 / 10;
        if (w[k] < 2) {
            w[k] = 1;
        }
        if (w[k] >= 5) {
            w[k] = 5;
        }
    }
    w[0x2B] = D_80147A4C[arg0->unk43][0];
    w[0x2C] = D_80147A4C[arg0->unk43][1];
    w[0x2E] = D_80147A4C[arg0->unk43][2];
    w[0x2F] = D_80147A4C[arg0->unk43][3];
    w[0x31] = D_80147A4C[arg0->unk43][4];
    w[0x32] = D_80147A4C[arg0->unk43][5];
    w[0x33] = D_80147A4C[arg0->unk43][6];
    w[0x34] = D_80147A4C[arg0->unk43][7];
    if (arg0->unk4F & 0x20) {
        w[0x22] = 1;
        w[0x26] = 3;
    }
    if (arg0->unk4F & 2) {
        w[0x29] = 1;
    } else {
        w[0x29] = 0;
    }
    if (arg0->unk4F & 4) {
        func_800D9A10_ovl1(0xA4);
        func_800D9A10_ovl1(0xA5);
    }
    if (arg0->unk4F & 0x10) {
        func_800D9A10_ovl1(0xA2);
        func_800D9A10_ovl1(0xA3);
    }
    func_80106AEC_ovl5(arg2->unk4BC->unk2AF);
    for (i = 0; i < 16; i++) {
#ifdef TARGET_PC
        /* PC: the resource's bytes follow its 8-byte header (Ovl5Resource's data). */
        q = file->data;
#else
        q = file + 8;
#endif
        n = *q++;
        for (j = 0; j < n; j++) {
            id = *q++;
            hi = *q++;
            lo = *q++;
            val = lo | (hi << 8);
            hi2 = *q++;
            lo = *q++;
            slot = (hi2 << 8) | lo;
            if (id == *(arg0->unk50 + i)) {
                slots[slot].id = val;
            }
        }
    }
    for (i = 0; i < 0x124; i++) {
    }
    func_80005EC0(slots, p, w, p + 0xB8);
    func_800E31C4_ovl1(0xC00);
    if (slots != NULL) {
        func_8000093C(slots);
    }
    if (w != NULL) {
        func_8000093C(w);
    }
}
