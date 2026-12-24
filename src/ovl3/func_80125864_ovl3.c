#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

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
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[0xB];
    u16 unk62;
    u8 pad64[4];
    Sub *unk68;
} Part;

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    u8 pad114[2];
    s16 unk116;
    s16 unk118;
    u8 pad11A[0x266];
    u8 unk380[1];
} Game;

extern Game D_800A9478;
extern Vtx *D_80158328;

u32 func_80034AE0(Vtx *);
void func_8000A3B8(Gfx **);
s32 func_800E06D8_ovl1(Gfx **, s32);
s32 func_800E1024_ovl1(Gfx **, s32, s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C39C_ovl3(Vtx *, s32, s32, s32, s32, s32);

/* func_80125864_ovl3 - name: drawEntrantRows(gfx, part)
 *
 * Draws the rows of a list of entrants (inferred): alternate rows in pictures 0x4F and 0x51, the current entrant
 * (D_800A9478 + 0x116) lit, and each row's number D_800A9478 + 0x380 (func_800E1024_ovl1).
 */
void func_80125864_ovl3(Gfx **arg0, Part *arg1) {
    Gfx *g;
    Vtx *base;
    s32 first;
    s32 last;
    Pos *p;
    s32 i;
    s32 k;
    s32 n;

    g = *arg0;
    p = arg1->unk68->unk4;
    if (D_800A9478.unk112 < 8) {
        first = 0;
        last = D_800A9478.unk112;
    } else if (arg1->unk62 & 0x8000) {
        first = (arg1->unk62 & 0xF) - 1;
        last = (arg1->unk62 & 0xF) + 9;
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xED000128, 0x780304);
    } else {
        first = arg1->unk62;
        last = first + 8;
    }
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    base = D_80158328;
    for (i = first; i < last + 1; i++) {
        func_8011C39C_ovl3(D_80158328++, p[0].x, p[0].y + i * 14, 0, 0, 0xFF);
        func_8011C39C_ovl3(D_80158328++, p[1].x, p[0].y + i * 14, 0x7F, 0, 0);
    }
    for (k = 0; k < 2; k++) {
        func_800E06D8_ovl1(&g, k == 0 ? 0x4F : 0x51);
        for (i = first, n = 0; i < last; i++, n += 2) {
            if ((i & 1) != k) {
                GW(g++, 0x01004008, func_80034AE0(&base[n]));
                GW(g++, 0x02140004, 0x3E0);
                GW(g++, 0x02140006, 0x0FE003E0);
                GW(g++, 0x07000206, 0x604);
            }
        }
    }
    if (D_800A9478.unk116 >= 0 && D_800A9478.unk116 < D_800A9478.unk112) {
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xFB000000, -1);
        GW(g++, 0xFC51FEA3, 0x44FE773B);
        func_8011BD60_ovl3(g++, 0, arg1->unk56 >> 1);
        GW(g++, 0x01004008, func_80034AE0(&base[(D_800A9478.unk116 - first) * 2]));
        GW(g++, 0x02100004, -1);
        GW(g++, 0x02100006, 0xFF);
        GW(g++, 0x07000206, 0x604);
    }
    GW(g++, 0xE7000000, 0);
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    func_8000A3B8(&g);
    for (i = first, n = 0; i < last; i++, n += 2) {
        GW(g++, 0x01004008, func_80034AE0(&base[n]));
        GW(g++, 0x02140000, 0x06000000);
        GW(g++, 0x02140002, 0);
        GW(g++, 0x02140004, 0x060001E0);
        GW(g++, 0x02140006, 0x1E0);
        func_800E1024_ovl1(&g, D_800A9478.unk380[i], 0x80000032);
        GW(g++, 0x07000206, 0x604);
    }
    if (arg1->unk62 & 0x8000) {
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xED000000, 0x7803C0);
    }
    *arg0 = g;
}
