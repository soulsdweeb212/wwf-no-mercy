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
    char pad252[0xA80]; /* N64 +0x252 */
    u8 unkCC6;          /* N64 +0xCC6 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, unk20) == OVL5_SCENE_PC_OFFSET(0x20) &&
                   offsetof(Scene, unk250) == OVL5_SCENE_PC_OFFSET(0x250) &&
                   offsetof(Scene, unkCC6) == OVL5_SCENE_PC_OFFSET(0xCC6),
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
    char pad252[0xA74];
    u8 unkCC6;
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

s32 func_801386E0_ovl5(Scene *);
s32 func_80136C70_ovl5(void);
s32 func_800E5660_ovl1(s32);
s32 func_800E52A0_ovl1(void);
void func_801388D0_ovl5(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80136C7C_ovl5 and func_80108548_ovl5 */
void func_80136C7C_ovl5(s32, s32);
void func_80108548_ovl5(s32, s32);
#endif
void func_8011AF2C_ovl5(s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801390A8_ovl5 and func_801409D4_ovl5 */
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5();
#endif
s32 func_800E5B04_ovl1(void);
s32 func_800054C0(void);
s32 func_800E5744_ovl1(s32);
extern s32 D_80150310;
extern s32 D_80150318;
extern u8 D_8016D9E0;

/* Update of page 0 (cursor, choice -> page pages[choice]). */
void func_80108A5C_ovl5(Scene *arg0) {
    s32 pages[4] = { 1, 0x10, 0, 0x1A };
    Arg a;
    s32 dir;
    s32 i;
    s32 err;
    Entry *next;

    dir = 0;
    switch (func_801386E0_ovl5(arg0)) {
    case 1:
        return;
    case 3:
        switch (func_80136C70_ovl5()) {
        case 5:
            i = func_800E5660_ovl1(0);
            func_801388D0_ovl5(i);
            func_80136C7C_ovl5(i, 0);
            return;
        case 10:
        case 11:
            i = func_800E52A0_ovl1();
            func_801388D0_ovl5(i);
            if (i == 10 || i == 5) {
                func_80136C7C_ovl5(4, 2);
            } else if (i == 0) {
                func_80136C7C_ovl5(6, 2);
            } else {
                func_80136C7C_ovl5(i, 0);
            }
            return;
        case -2:
            func_80136C7C_ovl5(4, 2);
            return;
        }
    }
    i = arg0->unk18->unk0;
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
    if (arg0->unk18->unk0 != i) {
        func_80108548_ovl5(0x401, 0x80);
        func_801409D4_ovl5(1, D_80150310 + i, 0x17, 0, 0, 0);
        func_801409D4_ovl5(1, D_80150310 + arg0->unk18->unk0, 0x17, 1, 0, 0);
        a.n = 1;
        a.x = 80.0f;
        a.y = arg0->unk18->unk0 * 20.0f + 70.0f;
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
         * the addresses pass whole. */
        func_801409D4_ovl5(0, 10, 0xB, (intptr_t)&a, 0, 0);
#else
        func_801409D4_ovl5(0, 10, 0xB, &a, 0, 0);
#endif
        func_8011AF2C_ovl5((s32)a.x, (s32)a.y - 8, 0, dir);
        func_8011AF2C_ovl5((s32)a.x, (s32)a.y + 8, 0, dir);
        func_8011AF2C_ovl5((s32)a.x - 50, (s32)a.y, 1, dir);
        func_8011AF2C_ovl5((s32)a.x + 50, (s32)a.y, 1, dir);
    }
    if (arg0->unkE & 0x8000) {
        func_80108548_ovl5(0x402, 0x80);
        next = &arg0->unk20[pages[arg0->unk18->unk0]];
        switch (arg0->unk18->unk0) {
        case 0:
            func_801390A8_ovl5(0, 0x38, 171, 30, 0x60, 0x10, 0x4A38, 0x4A37, -1, -1, 0);
            arg0->unk250 = 0x14;
            break;
        case 1:
            func_801390A8_ovl5(0, 0x38, 155, 30, 0x40, 0x10, 0x4A2C, 0x4A2B, -1, -1, 0);
            arg0->unk250 = 0x13;
            break;
        case 2:
            D_8016D9E0 = 1;
            i = func_800E5B04_ovl1();
            if (i == 0) {
                next = &arg0->unk20[24];
                arg0->unk0 = 8;
            } else {
                err = func_800054C0();
                if ((i & 0xB) && (err == 1 || err == 11)) {
                    i = func_800E5744_ovl1(0);
                    if (i == 0) {
                        next = &arg0->unk20[23];
                        arg0->unk0 = 7;
                    } else {
                        func_801388D0_ovl5(i);
                        func_80136C7C_ovl5(i, 0);
                        return;
                    }
                } else {
                    func_801388D0_ovl5(err);
                    func_80136C7C_ovl5(2, 2);
                    return;
                }
            }
            func_801390A8_ovl5(0, 0x38, 155, 30, 0x40, 0x10, 0x4A06, 0x4A05, -1, -1, 0);
            arg0->unk250 = 0x15;
            arg0->unkCC6 = 0;
            break;
        }
        for (i = 0; i < D_80150318; i++) {
            if (i != arg0->unk18->unk0) {
                func_801409D4_ovl5(1, D_80150310 + i, 0xF, 5, 0, 0);
            } else if (i == 3) {
                func_801409D4_ovl5(1, D_80150310 + 3, 0xF, 5, 0, 0);
            } else {
                func_801409D4_ovl5(1, D_80150310 + i, 0x1B, 0, 0, 0);
            }
        }
        func_801409D4_ovl5(0, 0x38, 0x10, 10, 0, 0);
        func_801409D4_ovl5(0, 0x38, 0, 0, -200, 0);
        arg0->unk18 = next;
        if (arg0->unk18 != NULL) {
            arg0->unk18->unk4 = arg0->unk1C;
        }
        if (pages[arg0->unk1C->unk0] == 0x10) {
            for (i = 0x10; i < 0x13; i++) {
                arg0->unk20[i].unk4 = arg0->unk1C;
            }
        }
    } else if (arg0->unkE & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        func_801409D4_ovl5(1, D_80150310, 0xF, 5, 0, 3);
        arg0->unk18 = arg0->unk18->unk4;
    }
}
