#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses 0x801502E8 for a variable of its own; overlay 5's is D_801502E8_ovl5. */
#define D_801502E8 D_801502E8_ovl5
#endif

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Entry;
#else
typedef struct Entry {
    s32 unk0;
    struct Entry *unk4;
    char pad8[0xC];
} Entry;
#endif

typedef struct {
    char pad0[0x260];
    s32 unk260;
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;           /* N64 +0x000 */
    f32 unk4;           /* N64 +0x004 */
    char pad8[0x6];     /* N64 +0x008 */
    u16 unkE;           /* N64 +0x00E */
    char pad10[0x6];    /* N64 +0x010 */
    u16 unk16;          /* N64 +0x016 */
    Entry *unk18;       /* N64 +0x018 */
    Entry *unk1C;       /* N64 +0x01C */
    Entry unk20[0x1C];  /* N64 +0x020 */
    char pad250[0x270]; /* N64 +0x250 */
    Man *unk4BC;        /* N64 +0x4BC */
    s32 *unk4C0;        /* N64 +0x4C0 */
    s32 unk4C4;         /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, unk20) == OVL5_SCENE_PC_OFFSET(0x20) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    f32 unk4;
    char pad8[6];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    Entry *unk18;
    Entry *unk1C;
    Entry unk20[0x1C];
    char pad250[0x26C];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4;
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
typedef struct { s32 x; s32 y; } Pt;
typedef struct { s32 unk0; s32 unk4; } Row8;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 */
void func_80108548_ovl5(s32, s32);
#endif
void func_8010ACA0_ovl5(void);
void func_8011AF2C_ovl5(s32, s32, s32, s32);
void func_8011C458_ovl5(s32, s32, f32 *, f32 *);
u8 func_8011D630_ovl5(u8, Scene *);
void func_8013C4B4_ovl5(s32, s32, s32, Pt *, void *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
extern s32 D_801056DC;
extern u8 D_80147488;
extern s32 D_801475E0[][5];
extern Row8 D_80147734[];
extern u8 D_801477BC[];
extern f32 D_801502E4;
extern f32 D_801502E8;
extern s32 D_8015031C;
extern u8 D_8015033C;
extern u8 D_801503C0;
extern s32 D_801503C4;
extern s32 D_801503C8;

void func_8010C450_ovl5(Scene *arg0) {
    Arg a;
    Pt pts[3];
    s32 dir;
    s32 old;
    s32 i;

    dir = 0;
    if (func_8011D630_ovl5(D_801503C0, arg0)) {
        return;
    }
    D_801503C0 = 0;
    if ((arg0->unkE & 0x1000) && arg0->unk0 != 7) {
        func_80108548_ovl5(0x402, 0x80);
        D_801503C0 = 1;
        return;
    }
    if (D_8015033C != 0 && (arg0->unkE & 8)) {
        func_80108548_ovl5(0x402, 0x80);
        D_801503C0 = 6;
        return;
    }
    old = arg0->unk18->unk0;
    if (arg0->unk16 & 0x200) {
        if (arg0->unk18->unk0 == 13 && D_801503C8 == 2) {
            arg0->unk18->unk0 = 5;
        } else if (arg0->unk18->unk0 == 7 || arg0->unk18->unk0 == 8) {
            arg0->unk18->unk0 -= 10;
        } else if (arg0->unk18->unk0 == 15 || arg0->unk18->unk0 == 16) {
            arg0->unk18->unk0 -= 8;
        } else {
            arg0->unk18->unk0 -= 9;
        }
        dir = 3;
        if (arg0->unk18->unk0 < 0) {
            arg0->unk18->unk0 += 18;
        }
    }
    if (arg0->unk16 & 0x100) {
        if (arg0->unk18->unk0 == 13 && D_801503C8 == 2) {
            arg0->unk18->unk0 = 23;
        } else if (arg0->unk18->unk0 == 7 || arg0->unk18->unk0 == 8) {
            arg0->unk18->unk0 += 8;
        } else if (arg0->unk18->unk0 == 15 || arg0->unk18->unk0 == 16) {
            arg0->unk18->unk0 += 10;
        } else {
            arg0->unk18->unk0 += 9;
        }
        dir = 1;
        if (arg0->unk18->unk0 > 16) {
            arg0->unk18->unk0 -= 18;
        }
    }
    if (arg0->unk16 & 0x400) {
        arg0->unk18->unk0++;
        if (arg0->unk18->unk0 == 4 && D_801503C8 == 2) {
            arg0->unk18->unk0 = 5;
        }
        if (arg0->unk18->unk0 == 9) {
            arg0->unk18->unk0 = 0;
        }
        if (arg0->unk18->unk0 == 17) {
            arg0->unk18->unk0 = 9;
        }
        dir = 2;
    }
    if (arg0->unk16 & 0x800) {
        arg0->unk18->unk0--;
        if (arg0->unk18->unk0 == 4 && D_801503C8 == 2) {
            arg0->unk18->unk0 = 3;
        }
        if (arg0->unk18->unk0 == 8) {
            arg0->unk18->unk0 = 16;
        }
        if (arg0->unk18->unk0 == -1) {
            arg0->unk18->unk0 = 8;
        }
        dir = 0;
    }
    if (arg0->unk18->unk0 != old) {
        func_80108548_ovl5(0x401, 0x80);
        a.n = 2;
        if (arg0->unk18->unk0 < 9) {
            a.x = 70.0f;
            a.y = arg0->unk18->unk0 * 10 + 105;
        } else if (arg0->unk18->unk0 < 15) {
            a.x = 250.0f;
            a.y = (arg0->unk18->unk0 - 9) * 10 + 105;
        } else {
            a.x = 250.0f;
            a.y = (arg0->unk18->unk0 - 8) * 10 + 105;
        }
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
         * the addresses pass whole. */
        func_801409D4_ovl5(0, 10, 0xB, (intptr_t)&a, 0, 0);
#else
        func_801409D4_ovl5(0, 10, 0xB, &a, 0, 0);
#endif
        func_8011AF2C_ovl5((s32)a.x, (s32)a.y - 6, 0, dir);
        func_8011AF2C_ovl5((s32)a.x, (s32)a.y + 5, 0, dir);
        func_8011AF2C_ovl5((s32)a.x - 36, (s32)a.y, 1, dir);
        func_8011AF2C_ovl5((s32)a.x + 35, (s32)a.y, 1, dir);
        D_80147488 = 1;
    }
    if (arg0->unk18->unk0 == 15) {
        D_801056DC = 1;
    } else if (arg0->unk18->unk0 == 16) {
        D_801056DC = 3;
    } else {
        D_801056DC = 0;
    }
    if (arg0->unk16 & 0x10) {
        func_80108548_ovl5(0x407, 0x80);
        arg0->unk18 = &arg0->unk20[6];
        D_801056DC = 0;
    } else if (arg0->unk16 & 0x20) {
        func_80108548_ovl5(0x407, 0x80);
        arg0->unk18 = &arg0->unk20[4];
        D_801056DC = 0;
    } else if (arg0->unkE & 0x8000) {
        func_80108548_ovl5(0x402, 0x80);
        D_8015031C = arg0->unk18->unk0 + 4;
        if ((arg0->unk18 = &arg0->unk20[15]) != NULL) {
            arg0->unk18->unk4 = arg0->unk1C;
        }
        func_8010ACA0_ovl5();
    } else if (arg0->unkE & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        if (arg0->unk0 == 7) {
            for (i = 0; i < 6; i++) {
                func_801409D4_ovl5(0, i + 0x17, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, i + 0x1D, 0xF, 5, 0, 0);
            }
            func_801409D4_ovl5(0, 0x23, 0xF, 5, 0, 3);
            func_801409D4_ovl5(0, 0x2D, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2E, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x36, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x35, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2B, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x33, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2F, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x4C, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x4A, 0x12, 5, 0, 0);
            arg0->unk4C4 = 0x80;
            arg0->unk18 = arg0->unk18->unk4;
        } else {
            D_801503C0 = 3;
        }
    } else {
        arg0->unk4BC->unk260 -= arg0->unk4 * 80.0f;
        if (arg0->unk4 != 0.0f) {
            D_80147488 = 1;
        }
        arg0->unk4C4 = 4;
        *arg0->unk4C0 = D_801475E0[arg0->unk18->unk0][0];
        if (D_80147734[arg0->unk18->unk0].unk0 != -1 && D_801503C4 <= 0) {
            if (D_80147488 != 0) {
                func_8011C458_ovl5(D_80147734[arg0->unk18->unk0].unk0, D_80147734[arg0->unk18->unk0].unk4, &D_801502E4, &D_801502E8);
                D_80147488 = 0;
            }
            if (arg0->unk18->unk0 < 9) {
                pts[0].x = 100;
                pts[0].y = arg0->unk18->unk0 * 10 + 105;
                pts[2].x = D_801502E4;
                pts[2].y = D_801502E8;
            } else if (arg0->unk18->unk0 < 15) {
                pts[0].x = D_801502E4;
                pts[0].y = D_801502E8;
                pts[2].x = 220;
                pts[2].y = (arg0->unk18->unk0 - 9) * 10 + 105;
            } else {
                pts[0].x = D_801502E4;
                pts[0].y = D_801502E8;
                pts[2].x = 220;
                pts[2].y = (arg0->unk18->unk0 - 8) * 10 + 105;
            }
            pts[1].x = (pts[0].x + pts[2].x) / 2;
            pts[1].y = pts[0].y;
            func_8013C4B4_ovl5(1, 0x11, 3, pts, D_801477BC, 1, -1, -1);
            func_801409D4_ovl5(1, 0x11, 0, 5, 0, 0);
        } else {
            func_801409D4_ovl5(1, 0x11, 0, 0x80, 0, 0);
            if (D_801503C4 > 0) {
                D_801503C4--;
            }
        }
    }
}
