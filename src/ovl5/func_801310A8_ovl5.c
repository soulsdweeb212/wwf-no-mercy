#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page List;
#else
typedef struct {
    s32 unk0;
} List;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0xE];    /* N64 +0x000 */
    u16 unkE;        /* N64 +0x00E */
    u8 pad10[0x8];   /* N64 +0x010 */
    List *unk18;     /* N64 +0x018 */
    u8 pad1C[0x6F8]; /* N64 +0x01C */
    s32 unk4D4;      /* N64 +0x4D4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk4D4) == OVL5_SCENE_PC_OFFSET(0x4D4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0xE];
    u16 unkE;
    u8 pad10[8];
    List *unk18;
    u8 pad1C[0x4B8];
    s32 unk4D4;
} Scene;
#endif

typedef struct {
    s32 n;
    f32 x;
    f32 y;
    f32 unkC;
    f32 unk10;
} Arg;

u8 func_80130C6C_ovl5(s16 file, s32 i, s32 *arg2, u8 *arg3, u8 *name, u8 *text, u8 *arg6, s16 *arg7, s16 *arg8);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5, func_800D9A10_ovl1 and func_801409D4_ovl5 */
void func_80108548_ovl5(s32, s32);
void func_800D9A10_ovl1(u8);
s32 func_801409D4_ovl5();
#endif
s32 func_801458A0_ovl5(s32);
extern s16 D_801507B0;
extern u8 D_801507B2;
extern u8 D_801507B3;
extern s32 D_8016DA2C;

/* The "buy it?" window of the item list: 0 = closed, 1 = open, 2 = bought. */
s32 func_801310A8_ovl5(Scene *arg0, u8 arg1) {
    Arg pos;
    u8 name[0x40];
    u8 text[0x40];
    s32 price;
    u8 kind;
    u8 unk;
    s16 a;
    s16 b;

    if (arg1 == 1) {
        if ((arg0->unkE & 0x200) && arg0->unk18->unk0 != 0) {
            func_80108548_ovl5(0x401, 0x80);
            arg0->unk18->unk0 = 0;
            func_801409D4_ovl5(0, 0x48, 0x24, 1, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0x24, 0, 0, 0);
        }
        if ((arg0->unkE & 0x100) && arg0->unk18->unk0 == 0) {
            func_80108548_ovl5(0x401, 0x80);
            arg0->unk18->unk0 = 1;
            func_801409D4_ovl5(0, 0x48, 0x24, 0, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0x24, 1, 0, 0);
        }
        if (arg0->unkE & 0x8000) {
            if (arg0->unk18->unk0 != 0) {
                func_80108548_ovl5(0x403, 0x80);
                func_801409D4_ovl5(0, 0x3F, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x46, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x48, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x47, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x49, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x40, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x41, 0xF, 5, 0, 0);
                return 0;
            }
            func_801409D4_ovl5(0, 0x3F, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x46, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x48, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x47, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x40, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x41, 0xF, 5, 0, 0);
            D_801507B3 = 2;
            func_80130C6C_ovl5(D_801507B0, func_801458A0_ovl5(6), &price, &kind, name, text, &unk, &a, &b);
            func_800D9A10_ovl1(kind);
#ifdef TARGET_PC
            /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
             * the addresses pass whole. */
            func_801409D4_ovl5(2, func_801458A0_ovl5(8) + 0xC, 0x20, (intptr_t)&pos.x, (intptr_t)&pos.y, 0);
#else
            func_801409D4_ovl5(2, func_801458A0_ovl5(8) + 0xC, 0x20, &pos.x, &pos.y, 0);
#endif
            if (kind < 0xC) {
                func_801390A8_ovl5(1, 0xD, pos.x, pos.y, 0x28, 0xE, 0x4AA0, 0x4A9F, -1, -1, 0);
            } else {
                func_801390A8_ovl5(1, 0xD, pos.x, pos.y, 0x28, 0xE, 0x4AA4, 0x4AA3, -1, -1, 0);
            }
            pos.n = 8;
            pos.x = pos.y = 3.0f;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 0xD, 6, (intptr_t)&pos.x, (intptr_t)&pos.y, 0);
#else
            func_801409D4_ovl5(1, 0xD, 6, &pos.x, &pos.y, 0);
#endif
            pos.x = pos.y = 1.0f;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 0xD, 0xE, (intptr_t)&pos, 0, 0);
#else
            func_801409D4_ovl5(1, 0xD, 0xE, &pos, 0, 0);
#endif
            func_801409D4_ovl5(1, 0xD, 5, 45, 0, 0);
            func_801409D4_ovl5(1, 0xD, 0xD, -pos.n * 8, 0, 0);
            func_801409D4_ovl5(1, 0xD, 0x10, pos.n, 0, 0);
            func_801409D4_ovl5(1, 0xD, 0xA, -20000, 0, 0);
            price = (s32)(price * (f32)(100 - D_801507B2) * 0.01f) / 10 * 10;
            if (price < 10) {
                price = 10;
            }
            arg0->unk4D4 -= price;
            D_8016DA2C = pos.n;
            return 2;
        }
        if (arg0->unkE & 0x4000) {
            func_80108548_ovl5(0x403, 0x80);
            func_801409D4_ovl5(0, 0x3F, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x46, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x48, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x47, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x40, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x41, 0xF, 5, 0, 0);
            return 0;
        }
    } else {
        func_80108548_ovl5(0x413, 0x80);
        func_801458A0_ovl5(7);
        func_801409D4_ovl5(1, 0xD, 0, 0x80, 0, 0);
        return 0;
    }
    return arg1;
}
