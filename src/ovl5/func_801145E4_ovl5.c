#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150400 for a variable of its own; overlay 5's is D_80150400_ovl5. */
#define D_80150400 D_80150400_ovl5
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

typedef struct {
    char pad0[0x2F0];
    s16 unk2F0;
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0xE];     /* N64 +0x000 */
    u16 unkE;           /* N64 +0x00E */
    char pad10[0x6];    /* N64 +0x010 */
    u16 unk16;          /* N64 +0x016 */
    List *unk18;        /* N64 +0x018 */
    char pad1C[0x4C8];  /* N64 +0x01C */
    s16 unk2B0;         /* N64 +0x2B0 */
    u8 unk2B2;          /* N64 +0x2B2 */
    char pad2B3[0x20D]; /* N64 +0x2B3 */
    Man *unk4BC;        /* N64 +0x4BC */
    s32 *unk4C0;        /* N64 +0x4C0 */
    s32 unk4C4;         /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk2B0) == OVL5_SCENE_PC_OFFSET(0x2B0) &&
                   offsetof(Scene, unk2B2) == OVL5_SCENE_PC_OFFSET(0x2B2) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0xE];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    List *unk18;
    char pad1C[0x294];
    s16 unk2B0;
    u8 unk2B2;
    char pad2B3[0x209];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4;
} Scene;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 */
void func_80108548_ovl5(s32, s32);
#endif
s16 func_80114568_ovl5(s32);
u8 *func_8011B38C_ovl5(s32, u8 *);
u8 *func_8011B46C_ovl5(s32, u8 *);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern s32 D_8015031C;
extern s32 D_80150400;

void func_801145E4_ovl5(Scene *arg0) {
    u8 buf[0x20];
    s32 old;
    s32 max;
    s32 n;

    old = D_80150400;
    max = (D_8015031C != 0) ? 503 : 39;
    if ((arg0->unk16 & 0x800) && D_80150400 < max) {
        D_80150400++;
    }
    if ((arg0->unk16 & 0x400) && D_80150400 > 0) {
        D_80150400--;
    }
    if (D_8015031C == 0) {
        if (arg0->unk16 & 4) {
            if (D_80150400 >= 12 && D_80150400 < 36) {
                D_80150400 -= 12;
            } else if (D_80150400 >= 0 && D_80150400 < 36) {
                D_80150400 = 0;
            }
        }
        if (arg0->unk16 & 8) {
            if (D_80150400 < 24) {
                D_80150400 += 12;
            } else if (D_80150400 < 36) {
                D_80150400 = 35;
            }
        }
    } else {
        if (arg0->unk16 & 4) {
            if (D_80150400 >= 10 && D_80150400 < 500) {
                D_80150400 -= 10;
            } else if (D_80150400 >= 0 && D_80150400 < 500) {
                D_80150400 = 0;
            }
        }
        if (arg0->unk16 & 8) {
            if (D_80150400 < 490) {
                D_80150400 += 10;
            } else if (D_80150400 < 500) {
                D_80150400 = 499;
            }
        }
        if (arg0->unk16 & 2) {
            if (D_80150400 >= 100 && D_80150400 < 500) {
                D_80150400 -= 100;
            } else if (D_80150400 >= 0 && D_80150400 < 500) {
                D_80150400 = 0;
            }
        }
        if (arg0->unk16 & 1) {
            if (D_80150400 < 400) {
                D_80150400 += 100;
            } else if (D_80150400 < 500) {
                D_80150400 = 499;
            }
        }
    }
    if (old != D_80150400) {
        func_80108548_ovl5(0x404, 0x80);
        if (D_8015031C == 0) {
            func_8013AB54_ovl5(1, 0x16, 125, 120, 10, 12, func_8011B38C_ovl5(D_80150400, buf), 5, 0x1C, -1);
            func_801409D4_ovl5(1, 0x16, 0, 0x8005, 0, 0);
            arg0->unk4BC->unk2F0 = func_80114568_ovl5(D_80150400);
        } else {
            func_8013AB54_ovl5(1, 0x17, 125, 120, 10, 12, func_8011B46C_ovl5(D_80150400, buf), 5, 0x1C, -1);
            func_801409D4_ovl5(1, 0x17, 0, 0x8005, 0, 0);
            func_801409D4_ovl5(1, 0x22, 0x14, 1, 0, 3);
            if ((D_80150400 >= 0 && D_80150400 < 56) || (D_80150400 >= 56 && D_80150400 < 131) || D_80150400 == 500 ||
                D_80150400 == 503) {
                n = 2;
            } else if ((D_80150400 >= 131 && D_80150400 < 300) || D_80150400 == 501) {
                n = 1;
            } else {
                n = 0;
            }
            func_801409D4_ovl5(1, n + 0x22, 0x14, 0, 0, 0);
        }
        if (D_80150400 == 0) {
            func_801409D4_ovl5(1, 0x29, 0, 0x80, 0, 0);
        } else {
            func_801409D4_ovl5(1, 0x29, 0, 5, 0, 0);
        }
        if (D_80150400 == max) {
            func_801409D4_ovl5(1, 0x28, 0, 0x80, 0, 0);
        } else {
            func_801409D4_ovl5(1, 0x28, 0, 5, 0, 0);
        }
    }
    if (arg0->unkE & 0x8000) {
        func_80108548_ovl5(0x402, 0x80);
        if (D_8015031C == 0) {
            arg0->unk2B2 = D_80150400;
        } else {
            arg0->unk2B0 = D_80150400;
        }
        arg0->unk18 = arg0->unk18->unk4;
        arg0->unk4BC->unk2F0 = 0;
        arg0->unk4C4 = 0x80;
    } else if (arg0->unkE & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        arg0->unk18 = arg0->unk18->unk4;
        arg0->unk4BC->unk2F0 = 0;
        arg0->unk4C4 = 0x80;
    }
}
