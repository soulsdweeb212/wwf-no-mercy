#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses 0x801507E0 for a variable of its own; overlay 5's is D_801507E0_ovl5. */
#define D_801507E0 D_801507E0_ovl5
#endif

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page List;
#else
typedef struct List {
    s32 unk0;
    struct List *unk4;
} List;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0xE];    /* N64 +0x000 */
    u16 unkE;        /* N64 +0x00E */
    u8 pad10[0x6];   /* N64 +0x010 */
    u16 unk16;       /* N64 +0x016 */
    List *unk18;     /* N64 +0x018 */
    u8 pad1C[0x6E8]; /* N64 +0x01C */
    s32 unk4C4;      /* N64 +0x4C4 */
    s32 unk4C8;      /* N64 +0x4C8 */
    u8 pad4CC[0x8];  /* N64 +0x4CC */
    s32 unk4D4;      /* N64 +0x4D4 */
    s8 unk4D8;       /* N64 +0x4D8 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unk4C8) == OVL5_SCENE_PC_OFFSET(0x4C8) &&
                   offsetof(Scene, unk4D4) == OVL5_SCENE_PC_OFFSET(0x4D4) &&
                   offsetof(Scene, unk4D8) == OVL5_SCENE_PC_OFFSET(0x4D8),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0xE];
    u16 unkE;
    u8 pad10[6];
    u16 unk16;
    List *unk18;
    u8 pad1C[0x4A8];
    s32 unk4C4;
    s32 unk4C8;
    u8 pad4CC[8];
    s32 unk4D4;
    s8 unk4D8;
} Scene;
#endif

typedef struct {
    u8 unk0[0x80];
} Rec;

typedef struct {
    u8 pad0[0x20];
    u8 unk20;
    u8 pad21[0xF];
    u8 unk30[4];
    u8 pad34[0xC];
    Rec unk40[8];
} Pak;

s32 func_80036AD0(u8 *, char *, s32);
void func_800E4540_ovl1(void);
s32 func_800E5B04_ovl1(void);
s32 func_800E5BF4_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 (group A's section) */
void func_80108548_ovl5(s32, s32);
#endif
u8 *func_80130DF0_ovl5(s32, u8 *);
void func_80131710_ovl5(Scene *);
void func_80131848_ovl5(Scene *);
void func_80132F9C_ovl5(Scene *);
void func_80133278_ovl5(Scene *);
s32 func_80135DF8_ovl5(s32);
s32 func_80135E4C_ovl5(Scene *, Pak *, u8, s32);
u8 func_80136508_ovl5(void);
void func_801366E4_ovl5(Rec *, s8, Scene *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80136C7C_ovl5 */
void func_80136C7C_ovl5(s32, s32);
#endif
s32 func_801386E0_ovl5(Scene *);
void func_801388D0_ovl5();
s32 func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013B0D8_ovl5 and func_801409D4_ovl5 */
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
#ifdef TARGET_PC
/* PC: D_80090B94 is the s32 at +4 of D_80090B90, whose whole 0x10F4 bytes overlay 4 uses (docs/port.md, "Names inside
 * other objects"). */
extern u8 D_80090B90[];
#define D_80090B94 (*(s32 *)(D_80090B90 + 4))
#else
extern s32 D_80090B94;
#endif
extern u8 D_800A9350;
extern u8 D_80147A44;
extern char D_8014D560[]; /* "x %d" */
extern s32 D_801507E0;
extern Pak *D_801507E4;
extern s32 D_801507E8;
extern s32 D_801507EC;
extern s8 D_801507F0;
extern s8 D_801507F1;
extern s8 D_801507F2;
extern s32 D_801507F4;
extern s8 D_801507F8;
extern s8 D_801507F9;

/* Update of the Controller Pak page: row 0 leaves, row 1 moves money and medals, row 2 loads a superstar. */
void func_801352A4_ovl5(Scene *arg0) {
    u8 text[0x20];
    s32 old;
    s32 r;
    s32 i;

    switch (D_801507E0) {
    case 1:
        func_80131710_ovl5(arg0);
        return;
    case 2:
        func_80131848_ovl5(arg0);
        return;
    case 3:
        func_80132F9C_ovl5(arg0);
        return;
    case 4:
        func_80133278_ovl5(arg0);
        return;
    }
    if (func_801386E0_ovl5(arg0) == 1) {
        return;
    }
    if (D_801507F2 == 1) {
        if (D_801507EC == D_801507E8) {
            D_801507F2 = 2;
            return;
        }
        D_801507EC += func_80135DF8_ovl5(D_801507E8 - D_801507EC);
        D_801507F4 += func_80135DF8_ovl5(arg0->unk4D4 - D_801507F4);
        func_80108548_ovl5(0x404, 0x80);
        func_8013B0D8_ovl5(1, 7, 0x5E, 0xB2, 0xC, 0xA, func_80130DF0_ovl5(D_801507EC, text), 5, -0x14, 0, 0x60, 0xE, 0x4A10, 0x4A0F, -1, -1);
        func_8013B0D8_ovl5(1, 0x13, 0x10A, 0xB2, 0xC, 0xA, func_80130DF0_ovl5(D_801507F4, text), 5, -0x14, 0, 0x60, 0xE, 0x4A10, 0x4A0F, -1, -1);
        func_801409D4_ovl5(1, 7, 0, 0x8005, -200, 0);
        func_801409D4_ovl5(1, 0x13, 0, 0x8005, -200, 0);
        return;
    }
    if (D_801507F2 == 2) {
        if (D_801507F8 == D_801507F0) {
            D_801507F2 = 0;
            return;
        }
        D_801507F8 += func_80135DF8_ovl5(D_801507F0 - D_801507F8);
        D_801507F9 += func_80135DF8_ovl5(arg0->unk4D8 - D_801507F9);
        func_80108548_ovl5(0x404, 0x80);
        func_80036AD0(text, D_8014D560, D_801507F8);
        func_8013AB54_ovl5(1, 0xA, 0x5A, 0xC5, 0xC, 0x10, text, 5, -1, -1);
        func_80036AD0(text, D_8014D560, D_801507F9);
        func_8013AB54_ovl5(1, 0x16, 0x106, 0xC5, 0xC, 0x10, text, 5, -1, -1);
        func_801409D4_ovl5(1, 0xA, 0, 0x8005, 0, 0);
        func_801409D4_ovl5(1, 0x16, 0, 0x8005, 0, 0);
        return;
    }
    old = arg0->unk18->unk0;
    if ((arg0->unk16 & 0x400) && ++arg0->unk18->unk0 >= 3) {
        arg0->unk18->unk0 = 0;
    }
    if ((arg0->unk16 & 0x800) && --arg0->unk18->unk0 < 0) {
        arg0->unk18->unk0 = 2;
    }
    if (arg0->unk18->unk0 != old) {
        func_80108548_ovl5(0x401, 0x80);
        func_801409D4_ovl5(1, old + 0x19, 8, 0xFF7F7F7F, 0, 0);
        func_801409D4_ovl5(1, arg0->unk18->unk0 + 0x19, 8, -1, 0, 0);
        if (old == 2) {
            func_801409D4_ovl5(1, 5, 0, 5, 0, 1);
            func_801409D4_ovl5(1, 6, 0, 5, 0, 1);
            func_801409D4_ovl5(1, 7, 0, 5, -200, 0);
            func_801409D4_ovl5(1, 8, 0, 5, -300, 0);
            func_801409D4_ovl5(1, 9, 0, 5, 0, 3);
            func_801409D4_ovl5(1, 0x11, 0, 5, 0, 1);
            func_801409D4_ovl5(1, 0x12, 0, 5, 0, 1);
            func_801409D4_ovl5(1, 0x13, 0, 5, -200, 0);
            func_801409D4_ovl5(1, 0x14, 0, 5, -300, 0);
            func_801409D4_ovl5(1, 0x15, 0, 5, 0, 3);
            arg0->unk4C4 = 0x80;
            arg0->unk4C8 = 0x80;
            func_80135E4C_ovl5(arg0, NULL, 0xFF, 0);
        }
        if (arg0->unk18->unk0 == 2) {
            func_801409D4_ovl5(1, 5, 0, 0x80, 0, 1);
            func_801409D4_ovl5(1, 6, 0, 0x80, 0, 1);
            func_801409D4_ovl5(1, 7, 0, 0x80, 0, 3);
            func_801409D4_ovl5(1, 8, 0, 0x80, 0, 3);
            func_801409D4_ovl5(1, 9, 0, 0x80, 0, 3);
            func_801409D4_ovl5(1, 0x11, 0, 0x80, 0, 1);
            func_801409D4_ovl5(1, 0x12, 0, 0x80, 0, 1);
            func_801409D4_ovl5(1, 0x13, 0, 0x80, 0, 3);
            func_801409D4_ovl5(1, 0x14, 0, 0x80, 0, 3);
            func_801409D4_ovl5(1, 0x15, 0, 0x80, 0, 3);
            D_801507F1 = 0;
            D_80147A44 = func_80135E4C_ovl5(arg0, D_801507E4, 0, 1);
        }
    }
    if (arg0->unkE & 0x20) {
        if (arg0->unk18->unk0 == 2) {
            if (--D_801507F1 < 0) {
                D_801507F1 = 6;
            }
            D_80147A44 = func_80135E4C_ovl5(arg0, D_801507E4, D_801507F1, 0);
        }
    } else if (arg0->unkE & 0x10) {
        if (arg0->unk18->unk0 == 2) {
            if (++D_801507F1 >= 7) {
                D_801507F1 = 0;
            }
            D_80147A44 = func_80135E4C_ovl5(arg0, D_801507E4, D_801507F1, 0);
        }
    } else if (arg0->unkE & 0x8000) {
        switch (arg0->unk18->unk0) {
        case 0:
            func_80108548_ovl5(0x402, 0x80);
            D_801507E0 = 3;
            break;
        case 1:
            func_80108548_ovl5(0x402, 0x80);
            r = func_800E5B04_ovl1();
            if (r != 0) {
                func_80136C7C_ovl5(r, 1);
                break;
            }
            D_801507EC = 0;
            for (i = 0; i < 4; i++) {
                D_801507EC |= D_801507E4->unk30[i] << (i * 8);
            }
            D_801507F8 = D_801507E4->unk20;
            if (D_801507F8 != D_801507F0) {
                func_80136C7C_ovl5(7, 2);
                break;
            }
            D_801507EC = D_801507E8;
            D_801507F4 = arg0->unk4D4;
            D_801507F8 = D_801507F0;
            D_801507F9 = arg0->unk4D8;
            if (D_801507E8 + arg0->unk4D4 < 99999990) {
                arg0->unk4D4 = D_801507E8 + arg0->unk4D4;
                D_801507E8 = 0;
            } else {
                D_801507E8 = D_801507E8 + arg0->unk4D4 - 99999990;
                arg0->unk4D4 = 99999990;
            }
            if (D_801507F0 + arg0->unk4D8 < 5) {
                arg0->unk4D8 += D_801507F0;
                D_801507F0 = 0;
            } else {
                D_801507F0 = arg0->unk4D8 + D_801507F0 - 5;
                arg0->unk4D8 = 5;
            }
            if (D_801507EC != D_801507E8 || D_801507F8 != D_801507F0) {
                D_801507F2 = 1;
                for (i = 0; i < 4; i++) {
                    u8 b = D_801507E8 >> (i * 4); /* 4, not the 8 of the read above: as in the ROM */

                    D_801507E4->unk30[i] = b;
                }
                D_801507E4->unk20 = D_801507F0;
                r = func_800E5BF4_ovl1();
                func_801388D0_ovl5(r);
                func_80136C7C_ovl5(r, 1);
                if (r == 0) {
                    D_80090B94 = arg0->unk4D4;
                    D_800A9350 = arg0->unk4D8;
                    func_800E4540_ovl1();
                }
            }
            break;
        case 2:
            if (D_80147A44 != 0) {
                func_80108548_ovl5(0x402, 0x80);
                if (func_80136508_ovl5()) {
                    func_80136C7C_ovl5(3, 2);
                    break;
                }
                /* record 0 is not a superstar */
                func_801366E4_ovl5(&D_801507E4->unk40[D_801507F1] + 1, D_801507F1 + 1, arg0);
                D_80147A44 = func_80135E4C_ovl5(arg0, D_801507E4, D_801507F1, 1);
            }
            break;
        }
    } else if (arg0->unkE & 0x4000) {
        D_80147A44 = 0;
        func_80108548_ovl5(0x403, 0x80);
        D_801507E0 = 3;
    }
}
