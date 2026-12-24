#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
} Tex;

typedef struct {
    u8 pad0[0x54];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[0x10];
    Sub *unk68;
} Part;

typedef struct {
    u16 *unk0;
    s16 unk4;
    Pos *unk8;
    f32 unkC;
    f32 unk10;
} Row;

typedef struct {
    u8 pad0[8];
    s8 unk8[0x20];
} Rules;

extern s16 D_800457A4;
extern Rules D_80091CA0;
extern u16 D_801480D0[];
extern Row D_80150AA0[];
extern s8 D_80150CF4[];
extern s8 D_8015834C[];
extern s8 D_80158168;
extern Vtx *D_80158328;

u32 func_80034AE0(Vtx *);
void func_800DABC0_ovl1(s32, Range *, Range *);
Tex *func_800E06D8_ovl1(Gfx **, s32);
void func_8011BF8C_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_8011C5D4_ovl3(Gfx **, Pos *, Tex *, Range *, Range *, s32, s32);
void func_80122ABC_ovl3(Gfx **, Part *, Pos *, s32, s32, s32);
void func_80122FBC_ovl3(Gfx **, Part *, Pos *);

/* func_8012412C_ovl3 - name: drawRulePart(gfx, part, index)
 *
 * Draws a part of a rules screen (inferred): its frame (picture 0x4582 for row 7), its title character
 * (D_801480D0[index]), and a row of option boxes from the table D_80150AA0, the chosen one lit (D_80091CA0 + 8 or
 * D_8015834C, by the screen D_800457A4), each with its character.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_8012412C_ovl3(Gfx **arg0, Part *arg1, s32 arg2) {
    Pos pos[2];
    Range x;
    Range y;
    Gfx *g;
    Row *p;
    Tex *tex;
    s32 i;
    s32 j;
    s32 on;

    g = *arg0;
    if (arg1->unk57 != 0 || (D_800457A4 == 0x15 && D_80158168 == 0) || arg2 == 7) {
        on = 0x35;
        GW(g++, 0xFA000000, arg1->unk56);
    } else {
        func_80122FBC_ovl3(&g, arg1, arg1->unk68->unk4);
        on = 0x35;
        GW(g++, 0xFA000000, arg1->unk56 | 0x6FFF00);
    }
    func_800DABC0_ovl1(arg1->unk54, &x, &y);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    if (arg2 == 7) {
        tex = func_800E06D8_ovl1(&g, 0x4582);
        func_8011C5D4_ovl3(&g, arg1->unk68->unk4, tex, &x, &y, 2, 0);
        GW(g++, 0x07000206, 0x604);
    }
    if (arg1->unk57 == 0 && arg2 == 7) {
        GW(g++, 0xFA000000, arg1->unk56 | 0x6FFF00);
    }
    func_80122ABC_ovl3(&g, arg1, arg1->unk68->unk4, D_801480D0[arg2], on, 0);
    p = &D_80150AA0[arg2];
    tex = func_800E06D8_ovl1(&g, 0x4582);
    if (D_800457A4 == 0x15) {
        arg2 = D_80150CF4[arg2];
    }
    if (tex != NULL) {
        for (i = 0; i < p->unk4; i++) {
            switch (D_800457A4) {
            case 0x15:
                if (D_80091CA0.unk8[arg2] == i) {
                    on = 1;
                } else {
                    on = 0;
                }
                break;
            case 0x12:
                if (D_8015834C[arg2] == i) {
                    on = 1;
                } else {
                    on = 0;
                }
                break;
            }
            if (on) {
                GW(g++, 0xFA000000, arg1->unk56);
            } else {
                GW(g++, 0xFA000000, arg1->unk56 | 0x80808000);
            }
            for (j = 0; j < 2; j++) {
                pos[j].x = p->unk8[j + 2].x + p->unkC + p->unk10 * i;
                pos[j].y = p->unk8[j + 2].y;
                pos[j].z = p->unk8[j + 2].z;
                pos[j].flag = p->unk8[j + 2].flag;
            }
            tex = func_800E06D8_ovl1(&g, 0x4582);
            GW(g++, 0xE3001001, 0x8000);
            GW(g++, 0x01004008, func_80034AE0(D_80158328));
            func_8011BF8C_ovl3(D_80158328++, pos[0].x + x.min, pos[0].y + y.min, pos[1].x + x.max, pos[1].y + y.max, 0, 0, tex->unk4, tex->unk6);
            D_80158328 += 3;
            GW(g++, 0x07000206, 0x604);
            for (j = 0; j < 2; j++) {
                pos[j].x = p->unk8[j].x + p->unkC + p->unk10 * i;
                pos[j].y = p->unk8[j].y;
                pos[j].z = p->unk8[j].z;
                pos[j].flag = p->unk8[j].flag;
            }
            func_80122ABC_ovl3(&g, arg1, pos, p->unk0[i], 0x35, 0);
        }
    }
    *arg0 = g;
}
