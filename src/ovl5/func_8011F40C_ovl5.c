#include "common.h"

#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150508 and 0x80150648 for variables of its own; overlay 5's are D_80150508_ovl5 and
 * D_80150648_ovl5. Team is port_decls.h's CreateTeam, the rows of D_80150508_ovl5. */
#define D_80150508 D_80150508_ovl5
#define D_80150648 D_80150648_ovl5
typedef CreateTeam Team;
#else
typedef struct {
    s8 id;
    u8 unk1;
    s16 count;
    s16 ids[9];
} Team; /* 0x16 bytes */
#endif

#ifdef TARGET_PC
/* PC: port_decls.h's CreatePage, this record. */
typedef CreatePage Page;
#else
typedef struct Page {
    s32 unk0;
    struct Page *unk4;
} Page;
#endif

typedef struct {
    s8 pad0[0x254];
    f32 x;
    f32 y;
    f32 z;
    s32 unk260;
    s8 pad264[0xA4];
    s32 unk308;
} Sub;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;         /* N64 +0x000 */
    f32 unk4;         /* N64 +0x004 */
    f32 unk8;         /* N64 +0x008 */
    s8 padC[0x2];     /* N64 +0x00C */
    u16 unkE;         /* N64 +0x00E */
    s8 pad10[0x6];    /* N64 +0x010 */
    u16 unk16;        /* N64 +0x016 */
    Page *page;       /* N64 +0x018 */
    Page *unk1C;      /* N64 +0x01C */
    s8 pad20[0x28];   /* N64 +0x020 */
    Page unk34;       /* N64 +0x034 */
    s8 pad3C[0x418];  /* N64 +0x03C */
    s32 unk258;       /* N64 +0x258 */
    s32 unk25C;       /* N64 +0x25C */
    s32 unk260;       /* N64 +0x260 */
    s8 pad264[0x25C]; /* N64 +0x264 */
    Sub *sub;         /* N64 +0x4BC */
    s32 *unk4C0;      /* N64 +0x4C0 */
    s32 unk4C4;       /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, page) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, unk34) == OVL5_SCENE_PC_OFFSET(0x34) &&
                   offsetof(Scene, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Scene, unk25C) == OVL5_SCENE_PC_OFFSET(0x25C) &&
                   offsetof(Scene, unk260) == OVL5_SCENE_PC_OFFSET(0x260) &&
                   offsetof(Scene, sub) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    s8 padC[2];
    u16 unkE;
    s8 pad10[6];
    u16 unk16;
    Page *page;
    Page *unk1C;
    s8 pad20[0x14];
    Page unk34;
    s8 pad3C[0x21C];
    s32 unk258;
    s32 unk25C;
    s32 unk260;
    s8 pad264[0x258];
    Sub *sub;
    s32 *unk4C0;
    s32 unk4C4;
} Scene;
#endif

void func_80108548_ovl5(s16, u32);
void func_8011E93C_ovl5(Scene *);
void func_8011EA7C_ovl5(Scene *);
void func_8011F22C_ovl5(Scene *);
void func_8011F3BC_ovl5(Scene *);
s32 func_80120024_ovl5(Scene *);
s32 func_80120170_ovl5(Scene *);
s32 func_801203C0_ovl5(Scene *);
s32 func_80120550_ovl5(Scene *);
s32 func_80120D1C_ovl5(Scene *);
s32 func_801213A0_ovl5(Scene *);
void func_80121A6C_ovl5(Scene *, s32, s32);
void func_801221C4_ovl5(s32, Team *, u8, s32);
void func_80122660_ovl5(s32, s32, s32, Team *, u8, s32);
void func_80122C40_ovl5(s32, s32, s32, Team *, s32, u8);
void func_80123074_ovl5(s32, u8, u8, s32);
void func_80123318_ovl5(Scene *, u8);
#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern s32 D_801504FC;
extern s32 D_80150500;
extern s32 D_80150504;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150508 (D_80150508_ovl5) */
extern Team D_80150508[];
#endif
extern u8 D_80150610;
extern u8 D_80150611;
extern s32 D_80150620;
extern u8 D_80150624;
extern s32 D_80150638;
extern s32 D_8015063C;
extern s32 D_80150640;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150644 and D_80150648 (CreatePage *) */
extern Page *D_80150644;
extern Page *D_80150648;
#endif
extern s32 D_8016D9D4;
extern s32 D_8016DA2C;

void func_8011F40C_ovl5(Scene *arg0) {
    s32 dir = 0;
    u8 r = 0;
    u8 turn = 0;
    s32 old;
    s32 i;
    f32 t;

    switch (D_80150640) {
    case 1:
        func_8011E93C_ovl5(arg0);
        return;
    case 2:
        func_8011EA7C_ovl5(arg0);
        return;
    case 3:
        func_8011F22C_ovl5(arg0);
        return;
    case 4:
        func_8011F3BC_ovl5(arg0);
        return;
    case 5:
        if (D_80150644 != NULL) {
            arg0->page = D_80150644;
            if (D_8016D9D4 == 3) {
                arg0->page->unk4 = &arg0->unk34;
            } else {
                arg0->page->unk4 = arg0->unk1C;
            }
        } else {
            arg0->page = D_80150648;
        }
        D_80150640 = 0;
        return;
    }
    if (D_80150624 == 0) {
        func_80123074_ovl5(arg0->page->unk0, D_80150610, 1, arg0->unk258);
    }
    arg0->sub->unk260 -= arg0->unk4 * 80.0f;
    arg0->sub->z += arg0->unk8 * 15.0f;
    if (arg0->sub->z > -750.0f) {
        arg0->sub->z = -750.0f;
    }
    if (arg0->sub->z < -930.0f) {
        arg0->sub->z = -930.0f;
    }
    t = (-750.0f - arg0->sub->z) * (1 / 180.0f);
    arg0->sub->x = 30.0f - t * 10.0f;
    arg0->sub->y = 100.0f - t * 15.0f;
    switch (D_8016D9D4) {
    case 0:
        r = func_80120024_ovl5(arg0);
        break;
    case 1:
        r = func_80120170_ovl5(arg0);
        break;
    case 3:
        r = func_801203C0_ovl5(arg0);
        break;
    case 4:
        r = func_80120550_ovl5(arg0);
        break;
    case 5:
        r = func_80120D1C_ovl5(arg0);
        break;
    case 6:
        r = func_801213A0_ovl5(arg0);
        break;
    }
    if (r != 0) {
        old = arg0->page->unk0;
        if (arg0->unk16 & 0x200) {
            if (arg0->page->unk0 % 3 == 0) {
                arg0->unk16 |= 0x20;
                arg0->page->unk0 += 2;
                turn = 1;
            } else {
                arg0->page->unk0--;
            }
        }
        if (arg0->unk16 & 0x100) {
            if (arg0->page->unk0 % 3 == 2 || arg0->page->unk0 == D_801504FC - 1) {
                arg0->unk16 |= 0x10;
                arg0->page->unk0 = arg0->page->unk0 / 3 * 3;
                turn = 2;
            } else {
                arg0->page->unk0++;
            }
        }
        if (arg0->unk16 & 0x400) {
            s32 row;

            arg0->page->unk0 += 3;
            row = arg0->page->unk0 / 3;
            arg0->page->unk0 %= 3;
            if (row > (D_801504FC - 1) / 3) {
                row = 0;
            }
            arg0->page->unk0 += row * 3;
            while (arg0->page->unk0 >= D_801504FC) {
                arg0->page->unk0--;
            }
        }
        if (arg0->unk16 & 0x800) {
            s32 row;
            s32 last;

            arg0->page->unk0 -= 3;
            if (arg0->page->unk0 < 0) {
                row = -1;
            } else {
                row = arg0->page->unk0 / 3;
            }
            arg0->page->unk0 = (arg0->page->unk0 + 3) % 3;
            last = (D_801504FC - 1) / 3;
            if (row < 0) {
                row = last;
            }
            arg0->page->unk0 += row * 3;
            while (arg0->page->unk0 >= D_801504FC) {
                arg0->page->unk0--;
            }
        }
        if (D_8016D9D4 == 6) {
            if (arg0->page->unk0 >= D_801504FC) {
                arg0->page->unk0 = D_801504FC - 1;
            }
        }
        if (arg0->page->unk0 != old) {
            func_80108548_ovl5(0x406, 0x80);
            if (arg0->unk25C != 0) {
                func_80122660_ovl5(old, 0, D_80150500, D_80150508, D_80150610, 1);
            } else {
                func_80123074_ovl5(old, D_80150610, 0, -1);
            }
            arg0->unk258 = *(D_80150508[D_80150500].ids + arg0->page->unk0);
            arg0->unk25C = 0;
            func_80121A6C_ovl5(arg0, arg0->unk258, arg0->unk25C);
            func_80122C40_ovl5(arg0->page->unk0, arg0->unk25C, D_80150500, D_80150508, 1, D_80150620);
            arg0->unk260 = 8;
        }
        old = D_80150500;
        if (arg0->unk16 & 0x20) {
            D_80150500--;
            dir = 0x10;
            if (D_80150500 < 0) {
                D_80150500 = D_80150504 - 1;
            }
            if (turn == 0) {
                turn = 1;
            }
        } else if (arg0->unk16 & 0x10) {
            D_80150500++;
            dir = 8;
            if (D_80150500 >= D_80150504) {
                D_80150500 = 0;
            }
            if (turn == 0) {
                turn = 1;
            }
        }
        if (D_80150500 != old) {
            func_80108548_ovl5(0x407, 0x80);
            func_801409D4_ovl5(1, 0x37, 0, 0x80, 0, 1);
            func_801409D4_ovl5(1, 0x37, 7, 0, 0, 1);
            D_8016DA2C = 10;
            arg0->unk260 = 12;
            for (i = 0; i < 9; i++) {
                func_80123074_ovl5(i, D_80150610, 0, -1);
                func_80122660_ovl5(i, 0, old, D_80150508, D_80150610, dir | 4);
            }
            func_801221C4_ovl5(old, D_80150508, D_80150610, dir | 4);
            D_801504FC = (D_80150508 + D_80150500)->count;
            if (turn == 2 && D_801504FC != 0) {
                while (arg0->page->unk0 >= D_801504FC) {
                    arg0->page->unk0 -= 3;
                }
            } else if (arg0->page->unk0 >= D_801504FC) {
                arg0->page->unk0 = D_801504FC - 1;
            }
            D_80150610 ^= 1;
            for (i = 0; i < 9; i++) {
                func_80122660_ovl5(i, 0, D_80150500, D_80150508, D_80150610, dir | 2);
            }
            func_801221C4_ovl5(D_80150500, D_80150508, D_80150610, dir | 2);
            arg0->unk258 = *(D_80150508[D_80150500].ids + arg0->page->unk0);
            arg0->unk25C = 0;
            func_80121A6C_ovl5(arg0, arg0->unk258, arg0->unk25C);
            func_80122C40_ovl5(arg0->page->unk0, arg0->unk25C, D_80150500, D_80150508, 1, D_80150620);
        } else if (D_80150611 != 0) {
            old = arg0->unk25C;
            if (arg0->unkE & 1) {
                do {
                    arg0->unk25C++;
                    if (arg0->unk25C >= 4) {
                        arg0->unk25C = 0;
                    }
                } while (arg0->unk258 == D_80150638 && arg0->unk25C == D_8015063C);
            }
            if (arg0->unkE & 2) {
                do {
                    arg0->unk25C--;
                    if (arg0->unk25C < 0) {
                        arg0->unk25C = 3;
                    }
                } while (arg0->unk258 == D_80150638 && arg0->unk25C == D_8015063C);
            }
            if (arg0->unk25C != old) {
                func_80108548_ovl5(0x401, 0x80);
                func_80122660_ovl5(arg0->page->unk0, arg0->unk25C, D_80150500, D_80150508, D_80150610, 1);
                func_80123074_ovl5(arg0->page->unk0, D_80150610, 1, arg0->unk258);
                func_80121A6C_ovl5(arg0, arg0->unk258, arg0->unk25C);
                func_80122C40_ovl5(arg0->page->unk0, arg0->unk25C, D_80150500, D_80150508, 1, D_80150620);
                arg0->unk260 = 8;
            }
        }
    }
    if (D_8016D9D4 == 4 && (arg0->unk258 & 0x8000)) {
        func_80123318_ovl5(arg0, 0);
    } else {
        func_80123318_ovl5(arg0, D_80150611);
    }
    if (arg0->unk258 == D_80150638 && arg0->unk25C == D_8015063C) {
        arg0->unk25C++;
        if (arg0->unk25C >= 4) {
            arg0->unk25C = 0;
        }
        func_80122660_ovl5(arg0->page->unk0, arg0->unk25C, D_80150500, D_80150508, D_80150610, 1);
        func_80123074_ovl5(arg0->page->unk0, D_80150610, 1, arg0->unk258);
        func_80121A6C_ovl5(arg0, arg0->unk258, arg0->unk25C);
        func_80122C40_ovl5(arg0->page->unk0, arg0->unk25C, D_80150500, D_80150508, 1, D_80150620);
    }
    if (D_80150640 != 0) {
        arg0->unk4C4 = 0x80;
        arg0->sub->unk308 = 0x80;
    }
}
