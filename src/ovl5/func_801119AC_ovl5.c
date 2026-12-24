#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Node;
#else
typedef struct Node {
    s32 cursor;
    struct Node *back;
    char pad8[0xC];
} Node;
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
    Node *unk18;        /* N64 +0x018 */
    Node *unk1C;        /* N64 +0x01C */
    Node nodes[0x1C];   /* N64 +0x020 */
    char pad250[0x8];   /* N64 +0x250 */
    s32 unk258;         /* N64 +0x258 */
    char pad25C[0x1EC]; /* N64 +0x25C */
    s32 unk448[4];      /* N64 +0x448 */
    s32 unk458[4];      /* N64 +0x458 */
    u8 unk468[4];       /* N64 +0x468 */
    char pad46C[0x64];  /* N64 +0x46C */
    s32 unk4C4[1];      /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, nodes) == OVL5_SCENE_PC_OFFSET(0x20) &&
                   offsetof(Scene, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Scene, unk448) == OVL5_SCENE_PC_OFFSET(0x448) &&
                   offsetof(Scene, unk458) == OVL5_SCENE_PC_OFFSET(0x458) &&
                   offsetof(Scene, unk468) == OVL5_SCENE_PC_OFFSET(0x468) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    char pad4[0xA];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    Node *unk18;
    Node *unk1C;
    Node nodes[0x1C];
    char pad250[8];
    s32 unk258;
    char pad25C[0x1EC];
    s32 unk448[4];
    s32 unk458[4];
    u8 unk468[4];
    char pad46C[0x58];
    s32 unk4C4[1];
} Scene;
#endif

typedef struct {
    s32 n;
    f32 x;
    f32 y;
    f32 unkC;
    f32 unk10;
} Arg;

void func_800030F4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 */
void func_80108548_ovl5(s32, s32);
#endif
void func_80111910_ovl5(s32, s32, u8 *);
void func_8011AF2C_ovl5(s32, s32, s32, s32);
u8 func_8011D630_ovl5(u8, Scene *);
void func_8011E900_ovl5(s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
extern u8 D_8014BE10[];
extern u8 D_8014C410[];
extern u8 D_801503C0;
extern s32 *D_8016D9D0;
extern s32 D_8016D9D4;
extern u8 D_8016D9D8;
extern s32 *D_8016D9DC;

void func_801119AC_ovl5(Scene *arg0) {
    s32 dir = 0;
    Arg pos;
    u8 name[0x20];
    s32 cur;
    s32 old;
    s32 i;

    *arg0->unk4C4 = 0x80;
    if (func_8011D630_ovl5(D_801503C0, arg0)) {
        return;
    }
    D_801503C0 = 0;
    if ((arg0->unkE & 0x1000) && arg0->unk0 != 7) {
        func_80108548_ovl5(0x402, 0x80);
        D_801503C0 = 1;
        return;
    }
    cur = arg0->unk18->cursor;
    if (D_8016D9D8 == 0) {
        old = *(arg0->unk468 + cur);
        if (arg0->unk16 & 0x200) {
            *(arg0->unk468 + arg0->unk18->cursor) = 0;
            dir = 3;
        }
        if (arg0->unk16 & 0x100) {
            *(arg0->unk468 + arg0->unk18->cursor) = 1;
            dir = 1;
        }
        if (*(arg0->unk468 + arg0->unk18->cursor) != (u8)old) {
            func_80108548_ovl5(0x405, 0x80);
            func_800030F4();
            switch ((u8)old) {
                case 0:
                    func_801409D4_ovl5(1, arg0->unk18->cursor + 7, 0x18, 0, 0, 0);
                    func_801409D4_ovl5(1, arg0->unk18->cursor + 0xF, 8, -1, 0, 0);
                    if (arg0->unk18->cursor == 3) {
                        func_8013AB54_ovl5(1, arg0->unk18->cursor + 0x17, 0xB9, arg0->unk18->cursor * 0x1B + 0x5F, 9, 0xB, D_8014BE10, 9,
                                           arg0->unk18->cursor, -1);
                    } else {
                        func_8013AB54_ovl5(1, arg0->unk18->cursor + 0x17, 0xB9, arg0->unk18->cursor * 0x1B + 0x5F, 9, 0xB, D_8014C410, 9,
                                           arg0->unk18->cursor, -1);
                    }
                    break;
                case 1:
                    func_801409D4_ovl5(1, arg0->unk18->cursor + 7, 0x18, 1, 0, 0);
                    func_801409D4_ovl5(1, arg0->unk18->cursor + 0xF, 8, 0xFF7F7F7F, 0, 0);
                    func_80111910_ovl5(arg0->unk448[arg0->unk18->cursor], arg0->unk458[arg0->unk18->cursor], name);
                    func_8013AB54_ovl5(1, arg0->unk18->cursor + 0x17, 0xB9, arg0->unk18->cursor * 0x1B + 0x5F, 9, 0xB, name, 9,
                                       arg0->unk18->cursor, -1);
                    break;
            }
            func_801409D4_ovl5(1, arg0->unk18->cursor + 0x17, 0, 0x8005, 0, 0);
            cur = -1;
        }
    }
    if (arg0->unk16 & 0x400) {
        dir = 2;
        if (++arg0->unk18->cursor >= 4) {
            arg0->unk18->cursor = 0;
        }
    }
    if (arg0->unk16 & 0x800) {
        if (--arg0->unk18->cursor < 0) {
            arg0->unk18->cursor = 3;
        }
        dir = 0;
    }
    if (arg0->unk18->cursor != cur) {
        func_80108548_ovl5(0x401, 0x80);
        pos.n = 2;
        pos.x = *(arg0->unk468 + arg0->unk18->cursor) * 0x28 + 0x73;
        if (arg0->unk18->cursor == 3) {
            pos.y = 186.0f;
        } else {
            pos.y = arg0->unk18->cursor % 4 * 0x1B + 0x64;
        }
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
         * the addresses pass whole. */
        func_801409D4_ovl5(0, 0xA, 0xB, (intptr_t)&pos, 0, 0);
#else
        func_801409D4_ovl5(0, 0xA, 0xB, &pos, 0, 0);
#endif
        func_8011AF2C_ovl5((s32)pos.x, (s32)pos.y - 0xF, 0, dir);
        func_8011AF2C_ovl5((s32)pos.x, (s32)pos.y + 0xF, 0, dir);
        func_8011AF2C_ovl5((s32)pos.x - 0xF, (s32)pos.y, 1, dir);
        func_8011AF2C_ovl5((s32)pos.x + 0xF, (s32)pos.y, 1, dir);
    }
    if (arg0->unk16 & 0x10) {
        func_80108548_ovl5(0x407, 0x80);
        arg0->unk18 = &arg0->nodes[4];
    } else if (arg0->unk16 & 0x20) {
        func_80108548_ovl5(0x407, 0x80);
        arg0->unk18 = &arg0->nodes[8];
    } else if ((arg0->unkE & 0x8000) && D_8016D9D8 == 0) {
        if (*(arg0->unk468 + arg0->unk18->cursor) == 0) {
            func_80108548_ovl5(0x402, 0x80);
            D_8016D9D0 = &arg0->unk448[arg0->unk18->cursor];
            D_8016D9DC = &arg0->unk458[arg0->unk18->cursor];
            func_8011E900_ovl5(arg0->unk258, -1);
            arg0->unk18 = &arg0->nodes[2];
            D_8016D9D4 = 1;
            for (i = 0; i < 6; i++) {
                func_801409D4_ovl5(0, i + 0x17, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, i + 0x1D, 0xF, 5, 0, 0);
            }
            func_801409D4_ovl5(0, 0x23, 0xF, 5, 0, 3);
            func_801409D4_ovl5(0, 0x2D, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2E, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2B, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x33, 0x12, 5, 0, 0);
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
            func_801409D4_ovl5(0, 0x2B, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x33, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x4A, 0x12, 5, 0, 0);
            *arg0->unk4C4 = 0x80;
            arg0->unk18 = arg0->unk18->back;
        } else {
            D_801503C0 = 3;
        }
    }
}
