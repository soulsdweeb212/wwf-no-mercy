#include "common.h"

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

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;           /* N64 +0x000 */
    char pad4[0xA];     /* N64 +0x004 */
    u16 unkE;           /* N64 +0x00E */
    char pad10[0x6];    /* N64 +0x010 */
    u16 unk16;          /* N64 +0x016 */
    Entry *unk18;       /* N64 +0x018 */
    Entry *unk1C;       /* N64 +0x01C */
    Entry unk20[0x1C];  /* N64 +0x020 */
    s16 unk250;         /* N64 +0x250 */
    char pad252[0x16];  /* N64 +0x252 */
    char unk268[0x15];  /* N64 +0x268 */
    char unk27D[0xB];   /* N64 +0x27D */
    char unk288[0x2B];  /* N64 +0x288 */
    u8 unk2B3;          /* N64 +0x2B3 */
    u8 unk2B4;          /* N64 +0x2B4 */
    char pad2B5[0x21B]; /* N64 +0x2B5 */
    s32 unk4C4;         /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, unk20) == OVL5_SCENE_PC_OFFSET(0x20) &&
                   offsetof(Scene, unk250) == OVL5_SCENE_PC_OFFSET(0x250) &&
                   offsetof(Scene, unk268) == OVL5_SCENE_PC_OFFSET(0x268) &&
                   offsetof(Scene, unk27D) == OVL5_SCENE_PC_OFFSET(0x27D) &&
                   offsetof(Scene, unk288) == OVL5_SCENE_PC_OFFSET(0x288) &&
                   offsetof(Scene, unk2B3) == OVL5_SCENE_PC_OFFSET(0x2B3) &&
                   offsetof(Scene, unk2B4) == OVL5_SCENE_PC_OFFSET(0x2B4) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    char pad4[0xA];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    Entry *unk18;
    Entry *unk1C;
    Entry unk20[0x1C];
    s16 unk250;
    char pad252[0x16];
    char unk268[0x15];
    char unk27D[0xB];
    char unk288[0x2B];
    u8 unk2B3;
    u8 unk2B4;
    char pad2B5[0x20F];
    s32 unk4C4;
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 */
void func_80108548_ovl5(s32, s32);
#endif
void func_8010ACA0_ovl5(void);
void func_80113B2C_ovl5(char *, char *, s32, s32, s32);
void func_8011AF2C_ovl5(s32, s32, s32, s32);
u8 func_8011D630_ovl5(u8, Scene *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011E488_ovl5 and func_801409D4_ovl5 */
void func_8011E488_ovl5(s32);
s32 func_801409D4_ovl5();
#endif
extern char D_8014BDC8[];
extern char D_8014BDD0[];
extern char D_8014BDDC[];
extern u8 D_801502E0;
extern s32 D_80150318;
extern s32 D_8015031C;
extern u8 D_8015033C;
extern u8 D_801503C0;
extern u8 D_8016D9D8;

void func_8010AE24_ovl5(Scene *arg0) {
    Arg a;
    s32 dir;
    s32 old;
    s32 i;

    dir = 0;
    if (D_801502E0 != 0) {
        arg0->unk250 = arg0->unk2B3 + 0x16;
        func_8011E488_ovl5(arg0->unk2B4);
        if (arg0->unkE & 0xC000) {
            arg0->unk250 = 0x14;
            func_8011E488_ovl5(-1);
            D_801502E0 = 0;
        }
        return;
    }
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
        D_801503C0 = 5;
        return;
    }
    old = arg0->unk18->unk0;
    if (arg0->unk16 & 0x400) {
        dir = 2;
        if (++arg0->unk18->unk0 >= D_80150318) {
            arg0->unk18->unk0 = 0;
        }
    }
    if (arg0->unk16 & 0x800) {
        if (--arg0->unk18->unk0 < 0) {
            arg0->unk18->unk0 = D_80150318 - 1;
        }
        dir = 0;
    }
    if (arg0->unk18->unk0 != old) {
        func_80108548_ovl5(0x401, 0x80);
        a.n = 2;
        a.x = 155.0f;
        a.y = arg0->unk18->unk0 * 12.0f + 106.0f;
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
        if (arg0->unk18->unk0 == 6 || arg0->unk18->unk0 == 7) {
            if (D_8015033C != 0) {
                func_801409D4_ovl5(0, 0x31, 2, 110, 218, 0);
                func_801409D4_ovl5(0, 0x34, 2, 138, 218, 0);
            } else {
                func_801409D4_ovl5(0, 0x31, 2, 180, 218, 0);
                func_801409D4_ovl5(0, 0x34, 2, 208, 218, 0);
            }
            func_801409D4_ovl5(0, 0x31, 0, 0x8005, 0, 0);
            func_801409D4_ovl5(0, 0x34, 0, 0x8005, 0, 0);
        } else {
            func_801409D4_ovl5(0, 0x31, 2, 180, 218, 0);
            func_801409D4_ovl5(0, 0x31, 0, 0x80, 0, 0);
            func_801409D4_ovl5(0, 0x34, 0, 0x80, 0, 0);
        }
    }
    if (arg0->unkE & 2) {
        if (arg0->unk18->unk0 == 6) {
            D_801502E0 = 1;
        }
        if (arg0->unk18->unk0 == 7) {
            D_801502E0 = 1;
        }
    } else if (arg0->unk16 & 0x10) {
        func_80108548_ovl5(0x407, 0x80);
        func_801409D4_ovl5(0, 0x31, 0x12, 5, 0, 0);
        func_801409D4_ovl5(0, 0x34, 0x12, 5, 0, 0);
        arg0->unk18 = &arg0->unk20[5];
    } else if (arg0->unk16 & 0x20) {
        func_80108548_ovl5(0x407, 0x80);
        func_801409D4_ovl5(0, 0x31, 0x12, 5, 0, 0);
        func_801409D4_ovl5(0, 0x34, 0x12, 5, 0, 0);
        arg0->unk18 = &arg0->unk20[9];
    } else if ((arg0->unkE & 0x8000) && D_8016D9D8 == 0) {
        func_80108548_ovl5(0x402, 0x80);
        if (arg0->unk18->unk0 != 6 && arg0->unk18->unk0 != 7) {
            func_801409D4_ovl5(0, 0x31, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x34, 0x12, 5, 0, 0);
        }
        switch (arg0->unk18->unk0) {
        case 0:
            func_8010ACA0_ovl5();
            func_80113B2C_ovl5(D_8014BDC8, arg0->unk268, 1, 0x14, -1);
            if ((arg0->unk18 = &arg0->unk20[3]) != NULL) {
                arg0->unk18->unk4 = arg0->unk1C;
            }
            break;
        case 1:
            func_8010ACA0_ovl5();
            func_80113B2C_ovl5(D_8014BDD0, arg0->unk27D, 1, 0xA, -1);
            if ((arg0->unk18 = &arg0->unk20[3]) != NULL) {
                arg0->unk18->unk4 = arg0->unk1C;
            }
            break;
        case 2:
            func_8010ACA0_ovl5();
            func_801409D4_ovl5(0, 0x36, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x35, 0xF, 5, 0, 0);
            func_80113B2C_ovl5(D_8014BDDC, arg0->unk288, 0, 0x10, -1);
            if ((arg0->unk18 = &arg0->unk20[3]) != NULL) {
                arg0->unk18->unk4 = arg0->unk1C;
            }
            break;
        case 3:
            func_8010ACA0_ovl5();
            if ((arg0->unk18 = &arg0->unk20[22]) != NULL) {
                arg0->unk18->unk4 = arg0->unk1C;
            }
            break;
        case 4:
            func_8010ACA0_ovl5();
            D_8015031C = 0;
            if ((arg0->unk18 = &arg0->unk20[13]) != NULL) {
                arg0->unk18->unk4 = arg0->unk1C;
            }
            break;
        case 5:
            func_8010ACA0_ovl5();
            D_8015031C = 1;
            if ((arg0->unk18 = &arg0->unk20[13]) != NULL) {
                arg0->unk18->unk4 = arg0->unk1C;
            }
            break;
        case 6:
            func_8010ACA0_ovl5();
            D_8015031C = 2;
            if ((arg0->unk18 = &arg0->unk20[14]) != NULL) {
                arg0->unk18->unk4 = arg0->unk1C;
            }
            break;
        case 7:
            func_8010ACA0_ovl5();
            D_8015031C = 3;
            if ((arg0->unk18 = &arg0->unk20[14]) != NULL) {
                arg0->unk18->unk4 = arg0->unk1C;
            }
            break;
        }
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
            func_801409D4_ovl5(0, 0x31, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x34, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2B, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x33, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2F, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x4C, 0x12, 5, 0, 0);
            arg0->unk4C4 = 0x80;
            arg0->unk18 = arg0->unk18->unk4;
            func_801409D4_ovl5(0, 0x4A, 0x12, 5, 0, 0);
        } else {
            D_801503C0 = 3;
        }
    }
}
