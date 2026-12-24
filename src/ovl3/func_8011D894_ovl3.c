#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u8 pad0[0x10];
} Vtx;

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
} Tex;

typedef struct {
    u16 unk0[16];
} Pal;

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
#define gDPLoadTLUTCmd(pkt, tile, count) gDPWords(pkt, _SHIFTL(0xF0, 24, 8), _SHIFTL(tile, 24, 3) | _SHIFTL(count, 14, 10))
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) gDPWords(pkt, _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
    _SHIFTL(tile, 24, 3) | _SHIFTL((MIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12))
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) gDPWords(pkt, _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
    _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12))
#define TXL2WORDS_4b(txls) MAX(1, ((txls) / 16))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))

#define gDPLoadTLUT(pkt, count, dram) { \
    gDPSetTextureImage(pkt, 0, 2, 1, dram); \
    gDPNoParam(pkt, 0xE8); \
    gDPSetTile(pkt, 0, 0, 0, 256, 7, 0, 0, 0, 0, 0, 0, 0); \
    gDPNoParam(pkt, 0xE6); \
    gDPLoadTLUTCmd(pkt, 7, count); \
    gDPNoParam(pkt, 0xE7); \
}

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

extern Pal D_800F39C0[];

Tex *func_800E0680_ovl1(s32, u8 **, u16 **);
s32 func_800DE954_ovl1(u16 *, s32, f32);
void func_800DE8F8_ovl1(Vtx *, s32);

/* func_8011D894_ovl3 - name: loadTintedPicture(gfx, vertices, picture, width, height, palette, alpha, colour)
 *
 * Loads a 4-bit picture (overlay 1's func_800E0680_ovl1) as a texture with palette `palette` of overlay 1's
 * D_800F39C0, tints it with one of five colours (by `colour`: 2, 3, 4, 6 or any other) at opacity alpha, colours the
 * four vertices (func_800DE8F8_ovl1, colour 4 when colour < 0), and gives the picture's width and height. Returns 0
 * when the picture is missing.
 *
 * Worth knowing:
 *   - func_800DE954_ovl1 is called on the picture's palette with 0.3333 (inferred: it dims it).
 */
s32 func_8011D894_ovl3(Gfx **arg0, Vtx *arg1, u16 arg2, s32 *arg3, s32 *arg4, s8 arg5, u8 arg6, s32 arg7) {
    s32 x[4]; /* x and y are unused, like the ones of func_80113DB4 */
    s32 y[4];
    Gfx *g = *arg0;
    u8 *img;
    u16 *pal;
    Tex *tex;

    tex = func_800E0680_ovl1(arg2, &img, &pal);
    if (tex == NULL) {
        *arg0 = g;
        return 0;
    }
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xE3000C00, 0x80000);
    GW(g++, 0xE200001C, 0x504240);
    GW(g++, 0xFB000000, 0xFF);
    func_800DE954_ovl1(pal, 0, 0.3333f);
    if (arg7 >= 0) {
        func_800DE8F8_ovl1(arg1, arg7);
    } else {
        func_800DE8F8_ovl1(arg1, 4);
    }
    switch (arg7) {
    case 3:
        GW(g++, 0xFA000000, 0xDF9F00 | arg6);
        break;
    case 4:
        GW(g++, 0xFA000000, 0x6E00DF00 | arg6);
        break;
    case 2:
        GW(g++, 0xFA000000, 0xF9F9F900 | arg6);
        break;
    case 6:
        GW(g++, 0xFA000000, 0xD6000600 | arg6);
        break;
    default:
        GW(g++, 0xFA000000, 0xFF00FF00 | arg6);
        break;
    }
    GW(g++, 0xE3001001, 0xC000);
    gDPLoadTLUT(g++, 15, &D_800F39C0[arg5]);
    gDPLoadTextureBlock_4b(g++, img, 3, tex->unk4, tex->unk6, 0, 2, 2, 0, 0, 0, 0);
    *arg3 = tex->unk4;
    *arg4 = tex->unk6;
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
    return 1;
}
