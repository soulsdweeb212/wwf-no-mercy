#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

typedef struct {
    s32 unk0;
    u8 *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
} Tex;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define gDPWords(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#define gDPSetTextureImage(pkt, f, s, w, i) gDPWords(pkt, _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), (u32)(i))
#define gDPNoParam(pkt, c) gDPWords(pkt, _SHIFTL(c, 24, 8), 0)
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) \
    gDPWords(pkt, _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9), \
        _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | \
        _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4))
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) gDPWords(pkt, _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
    _SHIFTL(tile, 24, 3) | _SHIFTL((MIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12))
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) gDPWords(pkt, _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
    _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12))
#define TXL2WORDS_4b(txls) MAX(1, ((txls) / 16))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))

#define gDPLoadTextureBlock_4b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { \
    gDPSetTextureImage(pkt, fmt, 2, 1, timg); \
    gDPSetTile(pkt, fmt, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); \
    gDPNoParam(pkt, 0xE6); \
    gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); \
    gDPNoParam(pkt, 0xE7); \
    gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); \
    gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); \
}

#define GW(pkt, a, b) gDPWords(pkt, (u32)(a), (u32)(b))
#define gSPVertex(pkt, v, n, v0) gDPWords(pkt, _SHIFTL(0x01, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), (u32)(v))
#define TRI(a, b, c) (_SHIFTL((a) * 2, 16, 8) | _SHIFTL((b) * 2, 8, 8) | _SHIFTL((c) * 2, 0, 8))
#define gSP1Quadrangle(pkt, a, b, c, d) gDPWords(pkt, _SHIFTL(0x07, 24, 8) | TRI(a, b, c), TRI(a, c, d))

extern Vtx *D_80158328;
u32 func_80034AE0(Vtx *);
void func_800E1448_ovl1(Gfx **, u8 *, s32, s32, s32, s32, s32, s32, s32);
void func_8011BF68_ovl3(Vtx *, s32, s32, s32, s32);
void func_8011CA60_ovl3(Gfx **, s32 *, s32 *, s32, s32, s32, s32);

/* func_8011CE80_ovl3 - name: drawTextInStrips(gfx, slot, x, y, firstVertex, width)
 *
 * Draws a drawn text (its 4-bit image) stretched over the ranges x and y, the image's width mapped onto `width`
 * (at least the text's own width). A text narrower than its tile (0x80 texels, 0x70 when 0x14 or more high) is one
 * quadrangle (func_8011CA60_ovl3); a wider one is cut into strips of that many texels, at most 7 cuts (8 returns 0),
 * each loaded
 * on its own (func_800E1448_ovl1). Returns the vertices used, from slot firstVertex on, or 0 when there is no text or
 * too many cuts.
 *
 * Worth knowing:
 *   - Flag 2 of the entry (+0x12) turns the quadrangles' winding.
 */
s32 func_8011CE80_ovl3(Gfx **arg0, Tex *arg1, s32 *arg2, s32 *arg3, s32 arg4, s32 arg5) {
    s32 x[8];
    Gfx *g;
    s32 end;
    s32 w;
    s32 n;
    s32 step;
    s32 i;
    s32 s;
    s32 k;
    s32 u;

    g = *arg0;
    if (arg1 == NULL) {
        return 0;
    }
    if (arg5 < arg1->unk10) {
        w = arg1->unk10;
    } else {
        w = arg5;
    }
    n = 4;
    step = 0x80;
    if (arg1->unkE >= 0x14) {
        step = 0x70;
    }
    if (arg1->unkC < step) {
        gDPLoadTextureBlock_4b(g++, (u32)arg1->unk4 - 0x80000000, 2, arg1->unkC, arg1->unkE, 0, 0, 0, 0, 0, 0, 0);
        func_8011CA60_ovl3(&g, arg2, arg3, 0, 0, w, arg1->unkE - 1);
        *arg0 = g;
        return 4;
    }
    s = step;
    i = 0;
    while (s < arg1->unk10) {
        x[i] = arg2[0] + (arg2[1] - arg2[0]) * s / w;
        i++;
        n += 2;
        s += step;
        if (i >= 8) {
            return 0;
        }
    }
    end = arg2[0] + (arg2[1] - arg2[0]) * arg1->unk10 / w;
    gSPVertex(g++, func_80034AE0(D_80158328), n, arg4);
    func_8011BF68_ovl3(D_80158328++, arg2[0], arg3[0], 0, 0);
    func_8011BF68_ovl3(D_80158328++, arg2[0], arg3[1], 0, arg1->unkE - 1);
    s = 0;
    for (k = 4, i = 0; k < n; k += 2, i++) {
        u = s - (s != 0);
        s += step;
        func_800E1448_ovl1(&g, arg1->unk4, 0, arg1->unkC, arg1->unkE, u, 0, s + 1, arg1->unkE);
        if (arg1->unk12 & 2) {
            gSP1Quadrangle(g++, arg4 + 2, arg4, arg4 + 1, arg4 + 3);
        } else {
            gSP1Quadrangle(g++, arg4, arg4 + 2, arg4 + 3, arg4 + 1);
        }
        func_8011BF68_ovl3(D_80158328++, x[i], arg3[0], s, 0);
        func_8011BF68_ovl3(D_80158328++, x[i], arg3[1], s, arg1->unkE - 1);
        arg4 += 2;
    }
    func_800E1448_ovl1(&g, arg1->unk4, 0, arg1->unkC, arg1->unkE, s - (s != 0), 0, arg1->unk10, arg1->unkE);
    if (arg1->unk12 & 2) {
        gSP1Quadrangle(g++, arg4 + 2, arg4, arg4 + 1, arg4 + 3);
    } else {
        gSP1Quadrangle(g++, arg4, arg4 + 2, arg4 + 3, arg4 + 1);
    }
    func_8011BF68_ovl3(D_80158328++, end, arg3[0], arg1->unk10 - 1, 0);
    func_8011BF68_ovl3(D_80158328++, end, arg3[1], arg1->unk10 - 1, arg1->unkE - 1);
    *arg0 = g;
    return n;
}
