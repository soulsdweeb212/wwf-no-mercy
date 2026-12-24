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
    char pad250[0x1EC]; /* N64 +0x250 */
    u8 unk43C[5];       /* N64 +0x43C */
    u8 unk441[5];       /* N64 +0x441 */
    char pad446[0x8A];  /* N64 +0x446 */
    s32 unk4C4[4];      /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, nodes) == OVL5_SCENE_PC_OFFSET(0x20) &&
                   offsetof(Scene, unk43C) == OVL5_SCENE_PC_OFFSET(0x43C) &&
                   offsetof(Scene, unk441) == OVL5_SCENE_PC_OFFSET(0x441) &&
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
    char pad250[0x1EC];
    u8 unk43C[5];
    u8 unk441[5];
    char pad446[0x7E];
    s32 unk4C4[4];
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
    s32 x;
    s32 y;
} Pt;

typedef struct {
    s32 unk0;
    s32 unk4;
} Row8;

s32 func_80036AD0(char *, char *, ...);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 */
void func_80108548_ovl5(s32, s32);
#endif
void func_8011AF2C_ovl5(s32, s32, s32, s32);
void func_8011C458_ovl5(s32, s32, f32 *, f32 *);
u8 func_8011D630_ovl5(u8, Scene *);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
void func_8013C4B4_ovl5(s32, s32, s32, Pt *, u32 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
extern u8 D_80147488;
extern char D_8014C358[]; /* "%d" */
extern f32 D_801502EC;
extern f32 D_801502F0;
extern s32 D_80150318;
extern u8 D_801503C0;
extern s32 D_801503D0;
extern u8 D_8016D9D8;

void func_8010FEFC_ovl5(Scene *arg0) {
    Arg pos;
    Row8 marks[10] = {
        { 5, 1 }, { 3, 0 }, { 0x10, 1 }, { 0xF, 0 }, { -1, 0 },
        { 5, 1 }, { 3, 0 }, { 0xB, 1 }, { 8, 0 }, { -1, 0 },
    };
    Pt pts[3];
    u32 colors[3] = { 0x7FFF3F3F, 0x7FFFC3C3, 0x5FFF7F7F };
    char text[0x20];
    s32 dir = 0;
    s32 points;
    s32 old;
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
    if (D_8016D9D8 == 0) {
        if (arg0->unk16 & 4) {
            if (arg0->unk18->cursor < 5) {
                if (*(arg0->unk43C + arg0->unk18->cursor) >= 2) {
                    func_80108548_ovl5(0x404, 0x80);
                    (*(arg0->unk43C + arg0->unk18->cursor))--;
                    points = 30;
                    for (i = 0; i < 5; i++) {
                        points -= *(arg0->unk43C + i);
                    }
                    for (i = 0; i < 5; i++) {
                        points -= *(arg0->unk441 + i);
                    }
                    func_80036AD0(text, D_8014C358, *(arg0->unk43C + arg0->unk18->cursor));
                    func_8013AB54_ovl5(1, arg0->unk18->cursor + 0xA, 0x64, arg0->unk18->cursor * 13 + 0x6E, 0xA, 0xC, text, 5, arg0->unk18->cursor, -1);
                    func_801409D4_ovl5(1, arg0->unk18->cursor + 0xA, 0, 0x8005, 0, 0);
                    func_80036AD0(text, D_8014C358, points);
                    func_8013AB54_ovl5(1, 0x18, 0x118, 0xB7, 0xA, 0xC, text, 5, 0x17, -1);
                    func_801409D4_ovl5(1, 0x18, 0, 0x8005, -2000, 0);
                }
            } else {
                if (*(arg0->unk43C + arg0->unk18->cursor) >= 2) {
                    func_80108548_ovl5(0x404, 0x80);
                    (*(arg0->unk43C + arg0->unk18->cursor))--;
                    points = 30;
                    for (i = 0; i < 5; i++) {
                        points -= *(arg0->unk43C + i);
                    }
                    for (i = 0; i < 5; i++) {
                        points -= *(arg0->unk441 + i);
                    }
                    func_80036AD0(text, D_8014C358, *(arg0->unk43C + arg0->unk18->cursor));
                    func_8013AB54_ovl5(1, arg0->unk18->cursor + 0xA, 0x104, (arg0->unk18->cursor - 5) * 13 + 0x6E, 0xA, 0xC, text, 5, arg0->unk18->cursor, -1);
                    func_801409D4_ovl5(1, arg0->unk18->cursor + 0xA, 0, 0x8005, 0, 0);
                    func_80036AD0(text, D_8014C358, points);
                    func_8013AB54_ovl5(1, 0x18, 0x118, 0xB7, 0xA, 0xC, text, 5, 0x17, -1);
                    func_801409D4_ovl5(1, 0x18, 0, 0x8005, -2000, 0);
                }
            }
        }
        if (arg0->unk16 & 8) {
            points = 30;
            if (arg0->unk18->cursor < 5) {
                for (i = 0; i < 5; i++) {
                    points -= *(arg0->unk43C + i);
                }
                for (i = 0; i < 5; i++) {
                    points -= *(arg0->unk441 + i);
                }
                if (points > 0 && *(arg0->unk43C + arg0->unk18->cursor) < 5) {
                    func_80108548_ovl5(0x404, 0x80);
                    (*(arg0->unk43C + arg0->unk18->cursor))++;
                    func_80036AD0(text, D_8014C358, *(arg0->unk43C + arg0->unk18->cursor));
                    func_8013AB54_ovl5(1, arg0->unk18->cursor + 0xA, 0x64, arg0->unk18->cursor * 13 + 0x6E, 0xA, 0xC, text, 5, arg0->unk18->cursor, -1);
                    points--;
                    func_801409D4_ovl5(1, arg0->unk18->cursor + 0xA, 0, 0x8005, 0, 0);
                    func_80036AD0(text, D_8014C358, points);
                    func_8013AB54_ovl5(1, 0x18, 0x118, 0xB7, 0xA, 0xC, text, 5, 0x17, -1);
                    func_801409D4_ovl5(1, 0x18, 0, 0x8005, -2000, 0);
                }
            } else {
                for (i = 0; i < 5; i++) {
                    points -= *(arg0->unk43C + i);
                }
                for (i = 0; i < 5; i++) {
                    points -= *(arg0->unk441 + i);
                }
                if (points > 0 && *(arg0->unk43C + arg0->unk18->cursor) < 5) {
                    func_80108548_ovl5(0x404, 0x80);
                    (*(arg0->unk43C + arg0->unk18->cursor))++;
                    func_80036AD0(text, D_8014C358, *(arg0->unk43C + arg0->unk18->cursor));
                    func_8013AB54_ovl5(1, arg0->unk18->cursor + 0xA, 0x104, (arg0->unk18->cursor - 5) * 13 + 0x6E, 0xA, 0xC, text, 5, arg0->unk18->cursor, -1);
                    points--;
                    func_801409D4_ovl5(1, arg0->unk18->cursor + 0xA, 0, 0x8005, 0, 0);
                    func_80036AD0(text, D_8014C358, points);
                    func_8013AB54_ovl5(1, 0x18, 0x118, 0xB7, 0xA, 0xC, text, 5, 0x17, -1);
                    func_801409D4_ovl5(1, 0x18, 0, 0x8005, -2000, 0);
                }
            }
        }
    }
    old = arg0->unk18->cursor;
    if (arg0->unk16 & 0x400) {
        arg0->unk18->cursor++;
        dir = 2;
        if (arg0->unk18->cursor % 5 == 0) {
            arg0->unk18->cursor -= 5;
        }
    }
    if (arg0->unk16 & 0x800) {
        arg0->unk18->cursor--;
        if ((arg0->unk18->cursor + 5) % 5 == 4) {
            arg0->unk18->cursor += 5;
        }
        dir = 0;
    }
    if (arg0->unk16 & 0x200) {
        arg0->unk18->cursor -= 5;
        if (arg0->unk18->cursor < 0) {
            arg0->unk18->cursor += 10;
        }
    }
    if (arg0->unk16 & 0x100) {
        arg0->unk18->cursor += 5;
        if (arg0->unk18->cursor >= D_80150318) {
            arg0->unk18->cursor -= 10;
        }
    }
    if (arg0->unk18->cursor != old) {
        func_80108548_ovl5(0x401, 0x80);
        pos.n = 2;
        pos.x = arg0->unk18->cursor / 5 * 160 + 100;
        pos.y = arg0->unk18->cursor % 5 * 13 + 110;
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
         * the addresses pass whole. */
        func_801409D4_ovl5(0, 0xA, 0xB, (intptr_t)&pos, 0, 0);
#else
        func_801409D4_ovl5(0, 0xA, 0xB, &pos, 0, 0);
#endif
        func_8011AF2C_ovl5((s32)pos.x, (s32)pos.y - 5, 0, dir);
        func_8011AF2C_ovl5((s32)pos.x, (s32)pos.y + 5, 0, dir);
        func_8011AF2C_ovl5((s32)pos.x - 5, (s32)pos.y, 1, dir);
        func_8011AF2C_ovl5((s32)pos.x + 5, (s32)pos.y, 1, dir);
        D_80147488 = 1;
    }
    if (arg0->unk16 & 0x10) {
        func_80108548_ovl5(0x407, 0x80);
        arg0->unk18 = &arg0->nodes[9];
    } else if (arg0->unk16 & 0x20) {
        func_80108548_ovl5(0x407, 0x80);
        arg0->unk18 = &arg0->nodes[7];
    } else {
        if (!(arg0->unkE & 0x8000)) {
            if (arg0->unkE & 0x4000) {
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
                return;
            }
        }
        if (marks[arg0->unk18->cursor].unk0 != -1 && D_801503D0 <= 0) {
            if (D_80147488 != 0) {
                func_8011C458_ovl5(marks[arg0->unk18->cursor].unk0, marks[arg0->unk18->cursor].unk4, &D_801502EC, &D_801502F0);
                D_80147488 = 0;
            }
            if (arg0->unk18->cursor < 5) {
                pts[0].x = 110;
                pts[0].y = arg0->unk18->cursor * 13 + 110;
                pts[2].x = D_801502EC;
                pts[2].y = D_801502F0;
            } else {
                pts[0].x = D_801502EC;
                pts[0].y = D_801502F0;
                pts[2].x = 250;
                pts[2].y = (arg0->unk18->cursor - 5) * 13 + 110;
            }
            pts[1].x = (pts[0].x + pts[2].x) / 2;
            pts[1].y = pts[0].y;
            func_8013C4B4_ovl5(1, 0x19, 3, pts, colors, 1, -1, -1);
            func_801409D4_ovl5(1, 0x19, 0, 5, 0, 0);
        } else {
            func_801409D4_ovl5(1, 0x19, 0, 0x80, 0, 0);
            if (D_801503D0 > 0) {
                D_801503D0--;
            }
        }
    }
}
