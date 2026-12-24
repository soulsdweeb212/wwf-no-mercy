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
/* PC: port_decls.h's CreatePage (the page to go back to, at +4, is an address). */
typedef CreatePage Page;
#else
typedef struct { s32 unk0; s32 unk4; } Page;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s8 pad0[0xE];    /* N64 +0x000 */
    u16 trig;        /* N64 +0x00E */
    s8 pad10[0x8];   /* N64 +0x010 */
    Page *page;      /* N64 +0x018 */
    s8 pad1C[0x470]; /* N64 +0x01C */
    s32 unk258;      /* N64 +0x258 */
    s32 unk25C;      /* N64 +0x25C */
    s32 unk260;      /* N64 +0x260 */
} Scene;
_Static_assert(offsetof(Scene, page) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Scene, unk25C) == OVL5_SCENE_PC_OFFSET(0x25C) &&
                   offsetof(Scene, unk260) == OVL5_SCENE_PC_OFFSET(0x260),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s8 pad0[0xE];
    u16 trig;
    s8 pad10[8];
    Page *page;
    s8 pad1C[0x23C];
    s32 unk258;
    s32 unk25C;
    s32 unk260;
} Scene;
#endif

void func_800E30B8_ovl1(void);
void func_80108548_ovl5(s16, u32);
void func_80120A74_ovl5(Scene *);
s32 func_801214C8_ovl5(Team *, u8, u8);
void func_80121A6C_ovl5(Scene *, s32, s32);
void func_80121B5C_ovl5(s32, s32 *, s32 *, s32, Team *);
void func_80121BD0_ovl5(u8);
void func_801221C4_ovl5(s32, Team *, u8, s32);
void func_80122660_ovl5(s32, s32, s32, Team *, u8, s32);
void func_80122C40_ovl5(s32, s32, s32, Team *, s32, u8);
void func_80123074_ovl5(s32, u8, u8, s32);
extern s32 D_801504FC;
extern s32 D_80150500;
extern s32 D_80150504;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150508 (D_80150508_ovl5) */
extern Team D_80150508[];
#endif
extern u8 D_80150610;
extern s32 D_80150614;
extern s32 D_80150618;
extern s32 D_8015061C;
extern s32 D_80150620;
extern s32 D_80150640;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150644 and D_80150648 (CreatePage *) */
extern s32 *D_80150644;
extern s32 D_80150648;
#endif
extern s32 D_8016DA2C;

s32 func_80120D1C_ovl5(Scene *arg0) {
    s32 i;

    if (D_80150620 == 2) {
        func_80120A74_ovl5(arg0);
        D_80150620 = 0;
        for (i = 0; i < 9; i++) {
            func_80122660_ovl5(i, 0, D_80150500, D_80150508, D_80150610, 4);
        }
        func_801221C4_ovl5(D_80150500, D_80150508, D_80150610, 4);
        D_80150610 ^= 1;
        arg0->unk258 = D_80150618;
        arg0->unk25C = D_8015061C;
        func_80121A6C_ovl5(arg0, arg0->unk258, arg0->unk25C);
        D_80150504 = func_801214C8_ovl5(D_80150508, 0, 0);
        func_80121B5C_ovl5(arg0->unk258, &D_80150500, &arg0->page->unk0, D_80150504, D_80150508);
        D_801504FC = (D_80150508 + D_80150500)->count;
        if (arg0->page->unk0 >= D_801504FC) {
            arg0->page->unk0 = D_801504FC - 1;
        }
        for (i = 0; i < 9; i++) {
            func_80122660_ovl5(i, 0, D_80150500, D_80150508, D_80150610, 2);
        }
        func_801221C4_ovl5(D_80150500, D_80150508, D_80150610, 2);
        func_80122C40_ovl5(-1, 0, 0, NULL, 2, 0);
        return 0;
    }
    if (arg0->trig & 0x8000) {
        func_80108548_ovl5(0x402, 0x80);
        switch (D_80150620) {
        case 0:
            func_80121BD0_ovl5(0);
            func_80123074_ovl5(arg0->page->unk0, D_80150610, 0, -1);
            D_8016DA2C = 0xF;
            for (i = 0; i < 9; i++) {
                func_80122660_ovl5(i, 0, D_80150500, D_80150508, D_80150610, 4);
            }
            func_801221C4_ovl5(D_80150500, D_80150508, D_80150610, 4);
            D_80150610 ^= 1;
            D_80150504 = func_801214C8_ovl5(D_80150508, 1, 1);
            func_80121B5C_ovl5(arg0->unk258, &D_80150500, &arg0->page->unk0, D_80150504, D_80150508);
            D_801504FC = (D_80150508 + D_80150500)->count;
            if (arg0->page->unk0 >= D_801504FC) {
                arg0->page->unk0 = D_801504FC - 1;
            }
            for (i = 0; i < 9; i++) {
                func_80122660_ovl5(i, 0, D_80150500, D_80150508, D_80150610, 2);
            }
            func_801221C4_ovl5(D_80150500, D_80150508, D_80150610, 2);
            D_80150614 = (D_80150508 + D_80150500)->id;
            D_80150618 = arg0->unk258;
            D_8015061C = arg0->unk25C;
            D_80150620 = 1;
            func_80122C40_ovl5(arg0->page->unk0, arg0->unk25C, D_80150500, D_80150508, 1, 1);
            break;
        case 1:
            func_80121BD0_ovl5(1);
            func_80123074_ovl5(arg0->page->unk0, D_80150610, 0, -1);
            D_8016DA2C = 0xF;
            D_80150620 = 2;
            D_8016DA2C = 0xF;
            break;
        }
        return 1;
    }
    if (arg0->trig & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        switch (D_80150620) {
        case 0:
            func_800E30B8_ovl1();
            D_80150644 = 0;
            D_80150640 = 3;
            D_80150648 = arg0->page->unk4;
            break;
        case 1:
            for (i = 0; i < 9; i++) {
                func_80122660_ovl5(i, 0, D_80150500, D_80150508, D_80150610, 4);
            }
            func_801221C4_ovl5(D_80150500, D_80150508, D_80150610, 4);
            D_80150610 ^= 1;
            D_80150504 = func_801214C8_ovl5(D_80150508, 0, 0);
            arg0->unk258 = D_80150618;
            arg0->unk25C = 0;
            func_80121A6C_ovl5(arg0, arg0->unk258, 0);
            func_80121B5C_ovl5(arg0->unk258, &D_80150500, &arg0->page->unk0, D_80150504, D_80150508);
            D_801504FC = (D_80150508 + D_80150500)->count;
            if (arg0->page->unk0 >= D_801504FC) {
                arg0->page->unk0 = D_801504FC - 1;
            }
            D_8016DA2C = 10;
            arg0->unk260 = 10;
            for (i = 0; i < 9; i++) {
                func_80122660_ovl5(i, 0, D_80150500, D_80150508, D_80150610, 2);
            }
            func_801221C4_ovl5(D_80150500, D_80150508, D_80150610, 2);
            D_80150620 = 0;
            func_80122C40_ovl5(-1, 0, 0, NULL, 2, 0);
            break;
        }
        return 0;
    }
    return 1;
}
