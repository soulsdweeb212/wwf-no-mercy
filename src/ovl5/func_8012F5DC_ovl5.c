#include "common.h"

typedef struct {
    u8 pad0[0x260];
    s32 unk260;
    u8 pad264[0x90];
    s16 unk2F4;
    s16 unk2F6;
    u8 pad2F8[6];
    s16 unk2FE;
    s16 unk300;
    u8 pad302[6];
    s32 unk308;
    u8 pad30C[0xC];
} Man; /* 0x318 bytes */

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Entry;
#else
typedef struct Entry {
    s32 unk0;
    struct Entry *unk4;
} Entry;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;        /* N64 +0x000 */
    f32 unk4;        /* N64 +0x004 */
    u8 pad8[0x6];    /* N64 +0x008 */
    u16 unkE;        /* N64 +0x00E */
    u8 pad10[0x6];   /* N64 +0x010 */
    u16 unk16;       /* N64 +0x016 */
    Entry *unk18;    /* N64 +0x018 */
    u8 pad1C[0x6D8]; /* N64 +0x01C */
    Man *unk4BC;     /* N64 +0x4BC */
    u8 pad4C0[0xC];  /* N64 +0x4C0 */
    s32 unk4C8;      /* N64 +0x4C8 */
    u8 pad4CC[0x8];  /* N64 +0x4CC */
    s32 unk4D4;      /* N64 +0x4D4 */
    u8 unk4D8;       /* N64 +0x4D8 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C8) == OVL5_SCENE_PC_OFFSET(0x4C8) &&
                   offsetof(Scene, unk4D4) == OVL5_SCENE_PC_OFFSET(0x4D4) &&
                   offsetof(Scene, unk4D8) == OVL5_SCENE_PC_OFFSET(0x4D8),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    f32 unk4;
    u8 pad8[6];
    u16 unkE;
    u8 pad10[6];
    u16 unk16;
    Entry *unk18;
    u8 pad1C[0x4A0];
    Man *unk4BC;
    u8 pad4C0[8];
    s32 unk4C8;
    u8 pad4CC[8];
    s32 unk4D4;
    u8 unk4D8;
} Scene;
#endif

extern s32 D_801507BC;
extern s16 D_801507B0;
extern u8 D_801507B3;
extern s8 D_801507B9;
extern s16 D_801507C0;
extern s16 D_801507C2;
extern s8 D_801507C4;
extern s8 D_801507C5;
#ifdef TARGET_PC
/* PC: D_80090B94 is the s32 at +4 of D_80090B90, whose whole 0x10F4 bytes overlay 4 uses (docs/port.md, "Names inside
 * other objects"). */
extern u8 D_80090B90[];
#define D_80090B94 (*(s32 *)(D_80090B90 + 4))
#else
extern s32 D_80090B94;
#endif
extern u8 D_800A9350;
extern s32 D_801056DC;

void func_8012E640_ovl5(Scene *);
void func_8012E778_ovl5(Scene *);
void func_8012F34C_ovl5(Scene *);
void func_8012F48C_ovl5(Scene *);
void func_8012FF2C_ovl5(s32, void *);
void func_80130108_ovl5(s32);
void func_80130234_ovl5(Scene *, s32);
u8 func_801310A8_ovl5(Scene *, u8);
u8 func_80130C6C_ovl5(s16, s32, s32 *, u8 *, u8 *, u8 *, u8 *, s16 *, s16 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9A5C_ovl1 */
u8 func_800D9A5C_ovl1(u8);
#endif
void func_800E4540_ovl1(void);
void func_800DA094_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011A54 and func_80108548_ovl5 (group A's section) */
s16 func_80011A54(s16);
void func_80108548_ovl5(s32, s32);
#endif
s32 func_801458A0_ovl5(s32);
void func_8013EC90_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_8012F5DC_ovl5(Scene *arg0) {
    u8 name[0x40];
    u8 text[0x40];
    s32 price;
    u8 kind;
    u8 type;
    s16 a;
    s16 b;
    s32 old;
    s32 i;
    s32 n;
    s32 last;
    s32 frame;

    switch (D_801507BC) {
    case 1:
        func_8012E640_ovl5(arg0);
        return;
    case 2:
        func_8012E778_ovl5(arg0);
        return;
    case 3:
        func_8012F34C_ovl5(arg0);
        return;
    case 4:
        func_8012F48C_ovl5(arg0);
        return;
    }
    if (D_801507B9 > 0) {
        if (--D_801507B9 == 1) {
            func_80130234_ovl5(arg0, func_801458A0_ovl5(6));
        }
    }
    if (D_801507B3 != 0) {
        D_801507B3 = func_801310A8_ovl5(arg0, D_801507B3);
    } else {
        old = func_801458A0_ovl5(6);
        if (arg0->unk16 & 0x800) {
            func_801458A0_ovl5(0);
        }
        if (arg0->unk16 & 0x400) {
            func_801458A0_ovl5(1);
        }
        if (arg0->unk16 & 8) {
            func_801458A0_ovl5(2);
        }
        if (arg0->unk16 & 4) {
            func_801458A0_ovl5(3);
        }
        if (old != func_801458A0_ovl5(6)) {
            func_80130108_ovl5(func_801458A0_ovl5(6));
            D_801507B9 = 6;
        }
        if (arg0->unkE & 0x10) {
            if (++D_801507C5 > 2) {
                D_801507C5 = 0;
            }
            func_8012FF2C_ovl5(D_801507C5, arg0);
            func_80108548_ovl5(0x407, 0x80);
            return;
        } else if (arg0->unkE & 0x20) {
            if (--D_801507C5 < 0) {
                D_801507C5 = 2;
            }
            func_8012FF2C_ovl5(D_801507C5, arg0);
            func_80108548_ovl5(0x407, 0x80);
            return;
        } else if (arg0->unkE & 0x8000) {
            func_80130C6C_ovl5(D_801507B0, func_801458A0_ovl5(6), &price, &kind, name, text, &type, &a, &b);
            if (!func_800D9A5C_ovl1(kind) && arg0->unk4D4 >= price) {
                D_801507B3 = 1;
                func_8013EC90_ovl5(0, 0x3F, 0xA0, 0x78, 0xC8, 0x64, -1, -1, 0);
                func_801409D4_ovl5(0, 0x3F, 0xA, -5000, 0, 0);
                if (kind < 12) {
                    func_8013AB54_ovl5(0, 0x40, 0xA0, 0x69, 10, 10, "Would you like to", 5, -1, -1);
                    func_8013AB54_ovl5(0, 0x41, 0xA0, 0x73, 10, 10, "contract this superstar?", 5, -1, -1);
                } else {
                    func_8013AB54_ovl5(0, 0x40, 0xA0, 0x69, 10, 10, "Would you like to", 5, -1, -1);
                    func_8013AB54_ovl5(0, 0x41, 0xA0, 0x73, 10, 10, "buy this item?", 5, -1, -1);
                }
                func_801409D4_ovl5(0, 0x46, 2, 0x78, 0x98, 0);
                func_801409D4_ovl5(0, 0x48, 2, 0x78, 0x98, 0);
                func_801409D4_ovl5(0, 0x40, 0xA, -10000, 0, 0);
                func_801409D4_ovl5(0, 0x41, 0xA, -10000, 0, 0);
                func_801409D4_ovl5(0, 0x3F, 0x10, 3, 0, 0);
                func_801409D4_ovl5(0, 0x46, 0x10, 3, 0, 0);
                func_801409D4_ovl5(0, 0x48, 0x10, 3, 0, 0);
                func_801409D4_ovl5(0, 0x47, 0x10, 3, 0, 0);
                func_801409D4_ovl5(0, 0x49, 0x10, 3, 0, 0);
                func_801409D4_ovl5(0, 0x40, 0x10, 3, 0, 0);
                func_801409D4_ovl5(0, 0x41, 0x10, 3, 0, 0);
                arg0->unk18->unk0 = 1;
                func_801409D4_ovl5(0, 0x48, 0x24, 0, 0, 0);
                func_801409D4_ovl5(0, 0x49, 0x24, 1, 0, 0);
            }
        } else if (arg0->unkE & 0x4000) {
            for (i = 0; i < 3; i++) {
                func_801409D4_ovl5(0, i + 0x17, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, i + 0x1D, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, i + 0x23, 0xF, 5, 0, 0);
            }
            func_801409D4_ovl5(0, 0x2D, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2E, 0xF, 5, 0, 0);
            func_801409D4_ovl5(1, 0, 0xF, 5, 0, 3);
            func_801409D4_ovl5(1, 4, 0, 0x80, 0, 0);
            func_801409D4_ovl5(1, 5, 0xF, 5, 0, 3);
            func_801409D4_ovl5(1, 8, 0xF, 5, 0, 0);
            func_801409D4_ovl5(1, 0xC, 0xF, 5, 0, 0);
            func_801409D4_ovl5(1, 0xA, 0x12, 5, 0, 0);
            func_801409D4_ovl5(1, 0xB, 0x12, 5, 0, 0);
            func_801409D4_ovl5(1, 6, 0, 0x80, 0, 0);
            func_801409D4_ovl5(1, 7, 0, 0x80, 0, 0);
            arg0->unk0 = 0;
            func_801409D4_ovl5(1, 0xE, 0, 0x80, 0, 0);
            func_801409D4_ovl5(1, 0xF, 0, 0x80, 0, 0);
            func_801409D4_ovl5(1, 0x10, 0, 0x80, 0, 0);
            func_801409D4_ovl5(1, 0x11, 0, 0x80, 0, 0);
            D_80090B94 = arg0->unk4D4;
            D_800A9350 = arg0->unk4D8;
            arg0->unk4C8 = 0x80;
            func_800E4540_ovl1();
            func_800DA094_ovl1();
            D_801056DC = 0;
            D_801507BC = 3;
        }
    }
    if (D_801507B0 == 0x4AAB) {
        if (arg0->unk4BC[1].unk308 == 4) {
            n = 0;
            for (i = 0; i < 2; i++) {
                last = func_80011A54(arg0->unk4BC[i].unk2F4);
                frame = arg0->unk4BC[i].unk2F6;
                if (frame == last) {
                    arg0->unk4BC[i].unk2F6 = frame - 1;
                    n++;
                }
            }
            if (n == 2) {
                if (D_801507C2 != 0) {
                    switch (D_801507C4) {
                    case 0:
                        arg0->unk4BC[0].unk300 = 1;
                        arg0->unk4BC[1].unk300 = 1;
                        arg0->unk4BC[0].unk2FE = D_801507C2;
                        arg0->unk4BC[1].unk2FE = D_801507C2 + 1;
                        D_801507C4++;
                        break;
                    case 1:
                        arg0->unk4BC[0].unk2FE = D_801507C2 + 2;
                        arg0->unk4BC[1].unk2FE = D_801507C2 + 3;
                        D_801507C4++;
                        break;
                    case 2:
                        func_80130234_ovl5(arg0, D_801507C0);
                        break;
                    }
                } else {
                    arg0->unk4BC[0].unk2F6 = 0;
                    arg0->unk4BC[1].unk2F6 = 0;
                }
            }
        }
    } else {
        arg0->unk4BC[0].unk260 -= arg0->unk4 * 80.0f;
    }
}
