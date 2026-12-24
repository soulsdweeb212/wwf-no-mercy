#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 s;
    s16 t;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Vtx;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 unk57;
    u8 pad58[0x10];
    Sub *unk68;
} Part;

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[4];
    u8 unkE;
    u8 padF[0x13];
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[15];
} Unk800BD4D0;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern Unk800BD4D0 D_800BD4D0;
extern Vtx *D_80158328;
extern u16 D_801480FC[];
extern u16 D_8014810C[];
extern u16 D_80148124[];

u32 func_80034AE0(void *);
void func_8000A3B8(Gfx **);
u8 *func_800DD740_ovl1(s32);
s32 func_800E06D8_ovl1(Gfx **, s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);
void func_8011D5C8_ovl3(Gfx **, u8 *, s32, Range *, Range *, s32, s32);
void func_8012B9E8_ovl3(Gfx **, Pos *, Team *);
void func_8012BBB0_ovl3(Gfx **, Pos *, Team *, s32);

/* func_8012C85C_ovl3 - name: drawCardMatch(gfx, part, match, flags)
 *
 * Draws match number match of the card D_800BD4D0 + 0xD8 (inferred): character 0xF197 when it is empty, else the
 * picture of its kind (D_80148124), its title pictures (D_801480FC, D_8014810C), picture 0x4854, its wrestlers'
 * names (func_8012B9E8_ovl3) and pictures (func_8012BBB0_ovl3).
 */
void func_8012C85C_ovl3(Gfx **arg0, Part *arg1, s32 arg2, s32 arg3) {
    Range x;
    Range y;
    Gfx *g;
    Pos *p;
    Team *team;

    g = *arg0;
    p = arg1->unk68->unk4;
    team = &D_800BD4D0.unkD8[arg2];
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    func_8000A3B8(&g);
    if (team->unk2[0] == 0) {
        x.min = p[2].x;
        y.min = p[2].y;
        x.max = p[3].x;
        y.max = p[3].y;
        func_8011D5C8_ovl3(&g, func_800DD740_ovl1(0xF197), 0x8030, &x, &y, 0x8000, 0x100);
    } else {
        x.min = p[4].x;
        y.min = p[4].y;
        x.max = p[5].x;
        y.max = p[5].y;
        GW(g++, 0x01004008, func_80034AE0(D_80158328));
        if (func_800E06D8_ovl1(&g, D_80148124[team->unkE * 2]) != 0) {
            if (D_80148124[team->unkE * 2 + 1] != 0) {
                func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, 0x5F, 0x1F);
                D_80158328 += 3;
            } else {
                func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, 0x7F, 0x1F);
                D_80158328 += 3;
            }
            GW(g++, 0x07000206, 0x604);
        }
        if (team->unk0 >= 0) {
            x.min = p[10].x;
            y.min = p[10].y;
            x.max = p[11].x;
            y.max = p[11].y;
            GW(g++, 0x01004008, func_80034AE0(D_80158328));
            if (func_800E06D8_ovl1(&g, D_801480FC[team->unk0]) != 0) {
                func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, 0x7F, 0x1F);
                D_80158328 += 3;
                GW(g++, 0x07000206, 0x604);
            }
            x.min = p[6].x;
            y.min = p[6].y;
            x.max = p[7].x;
            y.max = p[7].y;
            GW(g++, 0x01004008, func_80034AE0(D_80158328));
            if (func_800E06D8_ovl1(&g, D_8014810C[team->unk0]) != 0) {
                func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, 0x7F, 0xF);
                D_80158328 += 3;
                GW(g++, 0x07000206, 0x604);
            }
            x.min = p[8].x;
            y.min = p[8].y;
            x.max = p[9].x;
            y.max = p[9].y;
            GW(g++, 0x01004008, func_80034AE0(D_80158328));
            if (func_800E06D8_ovl1(&g, 0x4854) != 0) {
                func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, 0x7F, 0xF);
                D_80158328 += 3;
                GW(g++, 0x07000206, 0x604);
            }
        }
        GW(g++, 0xFA000000, arg1->unk56 | 0x6FFF00);
        func_8012B9E8_ovl3(&g, p, team);
        func_8012BBB0_ovl3(&g, p, team, arg1->unk56);
    }
    *arg0 = g;
}
