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
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    u8 pad0[0x4D];
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[5];
    s16 unk54;
    u8 pad56[0xA];
    u16 unk60;
    u8 pad62[6];
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74;
} Part;

typedef struct {
    u8 pad0[0x108];
    s16 unk108;
} Game;

extern Vtx *D_80158328;
extern Game D_800A9478;
extern u8 D_14FCD0[];

u32 func_80034AE0(Vtx *);
void func_800DAC40_ovl1(s32, Range *, Range *);
void func_800E0AF0_ovl1(Gfx **, s32, s32, s32);
void func_8011BF8C_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);

/* func_8011ED80_ovl3 - name: drawPartNumbers(gfx, part)
 *
 * Draws two numbers of one or two digits (picture 0x4588, digit rows of 0x30 by func_800E0AF0_ovl1) in a part's first
 * pair of points: a = +0x4D * n + k and b = +0x4E * n + k (swapped when +0x4D is odd), with n = +0x60 >> 4 & 0xF (1
 * when 0) and k = +0x60 & 0xF; the second upside down (inferred from its texture coordinates). The box widens by the
 * frame of D_800A9478 +0x108 (+0x74 == 1), none (2) or the part's own (+0x54).
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 *
 * Worth knowing:
 *   - func_80106B14_ovl3 calls it with a third argument, which it never reads.
 */
void func_8011ED80_ovl3(Gfx **arg0, Part *arg1) {
    Range x;
    Range y;
    Gfx *g;
    s32 timer;
    s32 n;
    s32 k;
    s32 a;
    s32 b;
    s32 q;

    g = *arg0;
    GW(g++, 0xDE000000, D_14FCD0);
    x.min = arg1->unk68->unk4[0].x;
    y.min = arg1->unk68->unk4[0].y;
    x.max = arg1->unk68->unk4[1].x;
    y.max = arg1->unk68->unk4[1].y;
    switch (arg1->unk74) {
    case 1:
        timer = D_800A9478.unk108;
        break;
    case 2:
        timer = 0;
        break;
    default:
        timer = arg1->unk54;
        break;
    }
    func_800DAC40_ovl1(timer, &x, &y);
    if (arg1->unk60 & 0xF0) {
        n = (arg1->unk60 & 0xF0) >> 4;
    } else {
        n = 1;
    }
    k = arg1->unk60 & 0xF;
    if (arg1->unk4D & 1) {
        b = arg1->unk4D * n + k;
        a = arg1->unk4E * n + k;
    } else {
        a = arg1->unk4D * n + k;
        b = arg1->unk4E * n + k;
    }
    q = a / 10;
    if (q != 0) {
        GW(g++, 0x01008010, func_80034AE0(D_80158328));
        func_8011BF8C_ovl3(D_80158328++, x.min - 0x10, y.min, 8, y.max, 0, 0, 0x1F, 0x2F);
        D_80158328 += 3;
        func_8011BF8C_ovl3(D_80158328++, -8, y.min, x.max + 0x10, y.max, 0, 0, 0x1F, 0x2F);
        D_80158328 += 3;
        func_800E0AF0_ovl1(&g, (a % 10) * 0x30, 0x30, 0x4588);
        GW(g++, 0x07080A0E, 0x80E0C);
        func_800E0AF0_ovl1(&g, q * 0x30, 0x30, 0x4588);
        GW(g++, 0x07000206, 0x604);
    } else {
        GW(g++, 0x01004008, func_80034AE0(D_80158328));
        func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, 0x1F, 0x2F);
        D_80158328 += 3;
        func_800E0AF0_ovl1(&g, a * 0x30, 0x30, 0x4588);
        GW(g++, 0x07000206, 0x604);
    }
    q = b / 10;
    if (q != 0) {
        GW(g++, 0x01008010, func_80034AE0(D_80158328));
        func_8011BF8C_ovl3(D_80158328++, x.min - 0x10, y.min, 8, y.max, 0, 0x2F, 0x1F, 0);
        D_80158328 += 3;
        func_8011BF8C_ovl3(D_80158328++, -8, y.min, x.max + 0x10, y.max, 0, 0x2F, 0x1F, 0);
        D_80158328 += 3;
        func_800E0AF0_ovl1(&g, (b % 10) * 0x30, 0x30, 0x4588);
        GW(g++, 0x070C0E0A, 0xC0A08);
        func_800E0AF0_ovl1(&g, q * 0x30, 0x30, 0x4588);
        GW(g++, 0x07040602, 0x40200);
    } else {
        GW(g++, 0x01004008, func_80034AE0(D_80158328));
        func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0x2F, 0x1F, 0);
        D_80158328 += 3;
        func_800E0AF0_ovl1(&g, b * 0x30, 0x30, 0x4588);
        GW(g++, 0x07040602, 0x40200);
    }
    *arg0 = g;
}
