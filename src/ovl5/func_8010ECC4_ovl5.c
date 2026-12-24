#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page (its first two fields are also named cursor and back), and
 * the view's fields lie where Ovl5Scene has them. The N64 view's unk422 runs up to +0x4C4, over the two addresses at
 * +0x4BC and +0x4C0; the code reads it at the entry cursor (0 to 12, the rows of ids and counts), so the PC's array
 * ends before them. */
typedef Ovl5Page Node;
typedef struct {
    s32 unk0;          /* N64 +0x000 */
    char pad4[0xA];    /* N64 +0x004 */
    u16 unkE;          /* N64 +0x00E */
    char pad10[6];     /* N64 +0x010 */
    u16 unk16;         /* N64 +0x016 */
    Node *unk18;       /* N64 +0x018 */
    Node *unk1C;       /* N64 +0x01C */
    Node nodes[0x1C];  /* N64 +0x020 */
    char pad250[0x1D2]; /* N64 +0x250 */
    s16 unk422[0x4D];  /* N64 +0x422 */
    char pad4BC[0x14]; /* N64 +0x4BC: Ovl5Scene's unk4BC and unk4C0 */
    s32 unk4C4;        /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, nodes) == OVL5_SCENE_PC_OFFSET(0x20) &&
                   offsetof(Scene, unk422) == OVL5_SCENE_PC_OFFSET(0x422) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct Node {
    s32 cursor;
    struct Node *back;
    char pad8[0xC];
} Node;

typedef struct {
    s32 unk0;
    char pad4[0xA];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    Node *unk18;
    Node *unk1C;
    Node nodes[0x1C];
    char pad250[0x1D2];
    s16 unk422[0x51];
    s32 unk4C4;
} Scene;
#endif

typedef struct {
    s32 n;
    f32 x;
    f32 y;
    f32 unkC;
    f32 unk10;
} Arg;

typedef struct {
    u8 v[13];
} Bytes13;
typedef struct {
    s32 v[13];
} Words13;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 */
void func_80108548_ovl5(s32, s32);
#endif
void func_8010ACA0_ovl5(void);
void func_8010DC80_ovl5(Scene *, u8, u8);
void func_8011AF2C_ovl5(s32, s32, s32, s32);
u8 func_8011D630_ovl5(u8, Scene *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
extern Bytes13 D_8014BF58;
extern Bytes13 D_8014BF68;
extern Words13 D_8014BF78;
extern u8 D_801503C0;
extern u8 D_801503CC;
extern u8 D_8016D9D8;

void func_8010ECC4_ovl5(Scene *arg0) {
    s32 dir = 0;
    Arg pos;
    Bytes13 rows = D_8014BF58;
    Words13 ids = D_8014BF78;
    Bytes13 counts = D_8014BF68;
    f32 y;
    s32 old;
    u8 page;
    s32 i;

    if (func_8011D630_ovl5(D_801503C0, arg0)) {
        return;
    }
    D_801503C0 = 0;
    if ((arg0->unkE & 0x1000) && arg0->unk0 != 7) {
        func_80108548_ovl5(0x402, 0x80);
        D_801503C0 = 1;
        return;
    }
    if (D_8016D9D8 == 0 && arg0->unk18->cursor != 0xC) {
        if (arg0->unk16 & 0x200) {
            if (arg0->unk422[arg0->unk18->cursor] > 0) {
                arg0->unk422[arg0->unk18->cursor]--;
                func_80108548_ovl5(0x405, 0x80);
            }
            func_801409D4_ovl5(1, arg0->unk18->cursor, 8, 0xFF7F7F7F, 0, 2);
            func_801409D4_ovl5(1, ids.v[arg0->unk18->cursor] + arg0->unk422[arg0->unk18->cursor], 8, -1, 0, 0);
        }
        if (arg0->unk16 & 0x100) {
            if (arg0->unk422[arg0->unk18->cursor] < counts.v[arg0->unk18->cursor] - 1) {
                arg0->unk422[arg0->unk18->cursor]++;
                func_80108548_ovl5(0x405, 0x80);
            }
            func_801409D4_ovl5(1, arg0->unk18->cursor, 8, 0xFF7F7F7F, 0, 2);
            func_801409D4_ovl5(1, ids.v[arg0->unk18->cursor] + arg0->unk422[arg0->unk18->cursor], 8, -1, 0, 0);
        }
    }
    old = arg0->unk18->cursor;
    page = D_801503CC;
    if (arg0->unk16 & 0x800) {
        if (old > 0) {
            dir = 0;
            arg0->unk18->cursor--;
            if (arg0->unk18->cursor == 5) {
                D_801503CC = 0;
            }
        }
    }
    if ((arg0->unk16 & 0x400) && arg0->unk18->cursor < 0xC) {
        dir = 2;
        arg0->unk18->cursor++;
        if (arg0->unk18->cursor == 6) {
            D_801503CC = 1;
        }
    }
    if ((arg0->unk16 & 8) && D_801503CC != 0) {
        D_801503CC = 0;
        arg0->unk18->cursor = 0;
    }
    if ((arg0->unk16 & 4) && D_801503CC == 0) {
        D_801503CC = 1;
        arg0->unk18->cursor = 6;
    }
    if (old != arg0->unk18->cursor) {
        func_80108548_ovl5(0x401, 0x80);
        pos.n = 2;
        pos.x = 60.0f;
        pos.y = 100.0f;
        if (D_801503CC == 0) {
            for (i = 0; i < arg0->unk18->cursor; i++) {
                pos.y += rows.v[i] * 12;
            }
        } else {
            for (i = 6; i < arg0->unk18->cursor; i++) {
                pos.y += rows.v[i] * 12;
            }
        }
        y = pos.y;
        if (rows.v[i] == 2) {
            y += 6.0f;
            pos.y = y;
        } else {
            pos.y = y; /* stored in both arms in the ROM */
        }
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
         * the addresses pass whole. */
        func_801409D4_ovl5(0, 0xA, 0xB, (intptr_t)&pos, 0, 0);
#else
        func_801409D4_ovl5(0, 0xA, 0xB, &pos, 0, 0);
#endif
        func_8011AF2C_ovl5((s32)pos.x, (s32)pos.y - 5, 0, dir);
        func_8011AF2C_ovl5((s32)pos.x, (s32)pos.y + 5, 0, dir);
        func_8011AF2C_ovl5((s32)pos.x - 0x28, (s32)pos.y, 1, dir);
        func_8011AF2C_ovl5((s32)pos.x + 0x28, (s32)pos.y, 1, dir);
    }
    if (page != D_801503CC) {
        func_80108548_ovl5(0x407, 0x80);
        func_8010DC80_ovl5(arg0, D_801503CC, 0);
    }
    if (arg0->unk16 & 0x10) {
        func_80108548_ovl5(0x407, 0x80);
        arg0->unk18 = &arg0->nodes[8];
    } else if (arg0->unk16 & 0x20) {
        func_80108548_ovl5(0x407, 0x80);
        arg0->unk18 = &arg0->nodes[6];
    } else if ((arg0->unkE & 0x8000) && D_8016D9D8 == 0) {
        if (arg0->unk18->cursor == 0xC) {
            func_80108548_ovl5(0x402, 0x80);
            func_8010ACA0_ovl5();
            if ((arg0->unk18 = &arg0->nodes[12]) != NULL) {
                arg0->nodes[12].back = arg0->unk1C;
            }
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
            arg0->unk4C4 = 0x80;
            arg0->unk18 = arg0->unk18->back;
        } else {
            D_801503C0 = 3;
        }
    }
}
