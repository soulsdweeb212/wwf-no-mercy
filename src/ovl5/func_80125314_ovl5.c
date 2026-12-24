#include "common.h"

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
    u8 pad0[0xE];    /* N64 +0x000 */
    u16 unkE;        /* N64 +0x00E */
    u8 pad10[0x6];   /* N64 +0x010 */
    u16 unk16;       /* N64 +0x016 */
    Entry *unk18;    /* N64 +0x018 */
    u8 pad1C[0x470]; /* N64 +0x01C */
    s32 unk258;      /* N64 +0x258 */
    s32 unk25C;      /* N64 +0x25C */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Scene, unk25C) == OVL5_SCENE_PC_OFFSET(0x25C),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0xE];
    u16 unkE;
    u8 pad10[6];
    u16 unk16;
    Entry *unk18;
    u8 pad1C[0x23C];
    s32 unk258;
    s32 unk25C;
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

#ifdef TARGET_PC
/* PC: the definitions' types of func_801409D4_ovl5 (its two values are pointer-wide integers; group D's section of
 * port_decls.h declares the same) and func_80108548_ovl5 (an s16 and a u32; group A's section). */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
void func_80108548_ovl5(s16 arg0, u32 arg1);
#else
s32 func_801409D4_ovl5();
void func_80108548_ovl5(s32, s32);
#endif
void func_801256FC_ovl5(s32, s32, s32, s32, s8 *);
void func_800E31C4_ovl1(s32);
void func_8011E8E0_ovl5(s32, s32);
extern s32 D_801504F8;
extern s32 D_801504FC;
extern s32 D_80150618;
extern s32 D_8015061C;
extern s8 D_8015064C[6];
extern u8 D_80150652;

void func_80125314_ovl5(Scene *arg0) {
    Arg a;
    s32 old = arg0->unk18->unk0;
    s32 i;

    if (D_80150652 == 0) {
        if (arg0->unk16 & 0x400) {
            do {
                if (++arg0->unk18->unk0 > D_801504FC) {
                    arg0->unk18->unk0 = 0;
                }
            } while (D_8015064C[arg0->unk18->unk0] == -1);
        }
        if (arg0->unk16 & 0x800) {
            do {
                if (--arg0->unk18->unk0 < 0) {
                    arg0->unk18->unk0 = D_801504FC;
                }
            } while (D_8015064C[arg0->unk18->unk0] == -1);
        }
        if (arg0->unkE & 0x1000) {
            if (arg0->unk18->unk0 == D_801504FC) {
                arg0->unkE = 0x8000;
            } else {
                arg0->unk18->unk0 = D_801504FC;
            }
        }
        if (arg0->unk18->unk0 != old) {
            func_80108548_ovl5(0x401, 0x80);
            if (old == D_801504FC) {
                func_801409D4_ovl5(1, 0x16, 8, 0xFFAFAFAF, 0, 0);
            }
            if (arg0->unk18->unk0 == D_801504FC) {
                func_801409D4_ovl5(1, 0x16, 8, -1, 0, 0);
            }
            a.n = 2;
            a.x = 90.0f;
            a.y = arg0->unk18->unk0 * 20.0f + 75.0f;
#ifdef TARGET_PC
            /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
             * port_decls.h), so the addresses pass whole. */
            func_801409D4_ovl5(0, 0xA, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(0, 0xA, 0xB, &a, 0, 0);
#endif
        }
    } else if (arg0->unkE & 0x1000) {
        arg0->unkE = 0x8000;
    }
    if (arg0->unkE & 0x8000) {
        if (arg0->unk18->unk0 == D_801504FC) {
            func_80108548_ovl5(0x413, 0x80);
            if (D_80150652 != 0) {
                for (i = 0; i < 4; i++) {
                    func_801256FC_ovl5(arg0->unk258, i, D_80150618, D_8015061C, D_8015064C);
                }
            } else {
                func_801256FC_ovl5(arg0->unk258, arg0->unk25C, D_80150618, D_8015061C, D_8015064C);
            }
            func_800E31C4_ovl1(arg0->unk258);
            arg0->unk18 = arg0->unk18->unk4;
            func_8011E8E0_ovl5(arg0->unk258, arg0->unk25C);
        } else {
            func_80108548_ovl5(0x402, 0x80);
            D_8015064C[arg0->unk18->unk0] ^= 1;
            if (D_8015064C[arg0->unk18->unk0] != 0) {
                func_801409D4_ovl5(1, arg0->unk18->unk0 + 0x10, 0, 5, 0, 0);
                func_801409D4_ovl5(1, arg0->unk18->unk0 * 2 + 5, 8, -1, 0, 0);
            } else {
                func_801409D4_ovl5(1, arg0->unk18->unk0 + 0x10, 0, 0x80, 0, 0);
                func_801409D4_ovl5(1, arg0->unk18->unk0 * 2 + 5, 8, 0xFFAFAFAF, 0, 0);
            }
        }
    } else if (arg0->unkE & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        func_801409D4_ovl5(1, D_801504F8, 0xF, 5, 0, 3);
        arg0->unk18 = arg0->unk18->unk4;
        func_8011E8E0_ovl5(D_80150618, D_8015061C);
    }
}
