#include "common.h"

#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150508 for a variable of its own; overlay 5's is D_80150508_ovl5. Team is port_decls.h's
 * CreateTeam, the rows of D_80150508_ovl5. */
#define D_80150508 D_80150508_ovl5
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
/* PC: port_decls.h's CreatePage (the page to go back to, at +4, is an address). */
typedef CreatePage Page;
#else
typedef struct { s32 unk0; s32 unk4; } Page;
#endif
typedef struct { s8 b[0x3F]; } Parts;

typedef struct {
    s8 pad0[0x254];
    f32 x;
    f32 y;
    f32 z;
    s32 unk260;
    s8 pad264[0x4B];
    Parts parts;
    s8 pad2EE[2];
    u16 unk2F0;
} Sub;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s8 pad0[0x18];    /* N64 +0x000 */
    Page *page;       /* N64 +0x018 */
    s8 pad1C[0x470];  /* N64 +0x01C */
    s32 unk258;       /* N64 +0x258 */
    s32 unk25C;       /* N64 +0x25C */
    s32 unk260;       /* N64 +0x260 */
    s8 pad264[0x25C]; /* N64 +0x264 */
    Sub *sub;         /* N64 +0x4BC */
    s32 *unk4C0;      /* N64 +0x4C0 */
    s8 pad4C4[0x18];  /* N64 +0x4C4 */
    s32 unk4DC;       /* N64 +0x4DC */
    s16 unk4E0[1];    /* N64 +0x4E0 */
} Scene;
_Static_assert(offsetof(Scene, page) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Scene, unk25C) == OVL5_SCENE_PC_OFFSET(0x25C) &&
                   offsetof(Scene, unk260) == OVL5_SCENE_PC_OFFSET(0x260) &&
                   offsetof(Scene, sub) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4DC) == OVL5_SCENE_PC_OFFSET(0x4DC) &&
                   offsetof(Scene, unk4E0) == OVL5_SCENE_PC_OFFSET(0x4E0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s8 pad0[0x18];
    Page *page;
    s8 pad1C[0x23C];
    s32 unk258;
    s32 unk25C;
    s32 unk260;
    s8 pad264[0x258];
    Sub *sub;
    s32 *unk4C0;
    s8 pad4C4[0x18];
    s32 unk4DC;
    s16 unk4E0[1];
} Scene;
#endif

s32 func_800D9DE8_ovl1(s32, s32, s16 *);
#ifdef TARGET_PC
/* PC: the definition's type (group A's section of port_decls.h declares the same): a u8. */
void func_8010783C_ovl5(u8 arg0);
#else
void func_8010783C_ovl5(s32);
#endif
void func_80121A6C_ovl5(Scene *, s32, s32);
void func_80121B5C_ovl5(s32, s32 *, s32 *, s32, Team *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80121CE4_ovl5 and func_80121E68_ovl5 (u8 parameters) */
void func_80121CE4_ovl5(s32);
void func_80121E68_ovl5(s32);
#endif
s32 func_801214C8_ovl5(Team *, u8, u8);
void func_801221C4_ovl5(s32, Team *, u8, s32);
void func_80122660_ovl5(s32, s32, s32, Team *, u8, s32);
void func_80122C40_ovl5(s32, s32, s32, Team *, s32, u8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80123E40_ovl5 (u8 parameters) */
void func_80123E40_ovl5(s32);
#endif
u8 func_80138EF8_ovl5(void);
#ifdef TARGET_PC
/* PC: the definition's types (group C's section of port_decls.h declares the same): the picture's and the palette's
 * resource ids are s16, which the definition narrows itself on the N64. */
void func_801390A8_ovl5(s32 layer, s32 n, s32 x, s32 y, s32 w, s32 h, s16 file, s16 palette, s32 parent, s32 brother,
                        s32 flags);
#else
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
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
extern s8 D_80150624;
extern s16 D_80150626;
extern s16 D_80150628;
extern u16 D_8015062A;
extern u8 D_8015062C;
extern s32 D_80150630;
extern s32 D_80150634;
extern s32 D_80150640;
extern s32 *D_8016D9D0;
extern s32 D_8016D9D4;
extern s32 *D_8016D9DC;
extern Parts D_8016D9E8;
extern s32 D_8016DA2C;

void func_8011EA7C_ovl5(Scene *arg0) {
    s32 i;

    if (func_80138EF8_ovl5() == 0) {
        return;
    }
    func_8010783C_ovl5(0);
    D_80150500 = 0;
    D_80150610 = 0;
    D_80150620 = 0;
    arg0->page->unk0 = 0;
    func_80121E68_ovl5(1);
    func_80121CE4_ovl5(1);
    arg0->unk4DC = func_800D9DE8_ovl1(0, 0, arg0->unk4E0);
    switch (D_8016D9D4) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 6:
        D_80150611 = 1;
        break;
    default:
        D_80150611 = 0;
        break;
    }
    if (D_8016D9D4 == 3) {
        D_80150504 = func_801214C8_ovl5(D_80150508, 1, 0);
    } else {
        D_80150504 = func_801214C8_ovl5(D_80150508, 0, 0);
    }
    if (D_8016D9D4 == 1 || D_8016D9D4 == 2) {
        D_80150626 = arg0->unk258;
        D_80150628 = arg0->unk25C;
        D_8015062A = arg0->sub->unk2F0;
        D_8016D9E8 = arg0->sub->parts;
        func_80121B5C_ovl5(*D_8016D9D0, &D_80150500, &arg0->page->unk0, D_80150504, D_80150508);
        arg0->unk25C = *D_8016D9DC;
    } else if (D_8015062C != 0) {
        func_80121B5C_ovl5(D_80150630, &D_80150500, &arg0->page->unk0, D_80150504, D_80150508);
        D_8015062C = 0;
        arg0->unk25C = D_80150634;
    } else {
        arg0->unk25C = 0;
    }
    D_801504FC = (D_80150508 + D_80150500)->count;
    func_801390A8_ovl5(1, 0x37, 0, 0, 0x2D, 0x2D, 0x4A9A, 0x4A99, -1, -1, 0x1000);
    func_801390A8_ovl5(1, 0x36, 0, 0, 0x2D, 0x2D, 0x4A98, 0x4A97, 0x37, -1, 0x1001);
    func_801409D4_ovl5(1, 0x37, 7, 0xFF, 0, 1);
    func_801409D4_ovl5(1, 0x36, 0x21, 0, 0, 0);
    func_801390A8_ovl5(1, 2, 0x7D, 0xC8, 0xE6, 0x30, 0x4A9C, 0x4A9B, -1, -1, 3);
    func_801390A8_ovl5(1, 0x3A, 0, 0, 0x10, 0x10, 0x49E8, 0x49E7, -1, -1, 0);
    func_801390A8_ovl5(1, 0x39, 0, 0, 0x10, 0x10, 0x49E8, 0x49E7, -1, -1, 0);
    func_801409D4_ovl5(1, 0x3A, 5, 90, 0, 0);
    func_801409D4_ovl5(1, 0x39, 5, 270, 0, 0);
    func_801409D4_ovl5(1, 0x39, 2, 0x8E, 0xCF, 0);
    func_801409D4_ovl5(1, 0x3A, 2, 0x9E, 0xD0, 0);
    func_8013AB54_ovl5(1, 0x2F, 0xBE, 0xD0, 0xC, 0xE, "Type", 5, -1, -1);
    func_801409D4_ovl5(1, 0x2F, 8, 0xFFC8C800, 0, 0);
    func_801390A8_ovl5(1, 0x30, 0xD6, 0xD0, 0x10, 0x12, 0x4A92, 0x4A91, -1, -1, 0);
    func_801390A8_ovl5(1, 0x3B, 0x52, 0xC8, 0x80, 0x30, 0x4A80, 0x4A7F, -1, -1, 1);
    arg0->sub->x = 30.0f;
    arg0->sub->y = 100.0f;
    arg0->sub->z = -750.0f;
    arg0->sub->unk260 = 0x8E3;
    *arg0->unk4C0 = -2;
    arg0->unk258 = *(D_80150508[D_80150500].ids + arg0->page->unk0);
    func_80121A6C_ovl5(arg0, arg0->unk258, arg0->unk25C);
    arg0->unk260 = 0x19;
    D_8016DA2C = 0x14;
    func_801221C4_ovl5(D_80150500, D_80150508, D_80150610, 2);
    for (i = 0; i < 9; i++) {
        if (i == arg0->page->unk0) {
            func_80122660_ovl5(i, arg0->unk25C, D_80150500, D_80150508, D_80150610, 2);
        } else {
            func_80122660_ovl5(i, 0, D_80150500, D_80150508, D_80150610, 2);
        }
    }
    func_80123E40_ovl5(1);
    func_80122C40_ovl5(arg0->page->unk0, arg0->unk25C, D_80150500, D_80150508, 2, D_80150620);
    if (D_8016D9D4 == 4 || D_8016D9D4 == 5) {
        func_80122C40_ovl5(-1, 0, 0, NULL, 2, 0);
    }
    D_80150624 = 0;
    D_80150640 = 0;
}
