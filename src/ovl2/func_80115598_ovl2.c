#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} Anim;

typedef struct {
    u8 pad0[0xDC];
    Anim *unkDC;
    s16 unkE0;
    s16 unkE2;
    u16 unkE4;
    s16 unkE6;
    u8 padE8[4];
    u16 unkEC;
    s16 unkEE;
} Unk80115598;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))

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
#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))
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

#define gDPLoadTextureBlock_8b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { \
    gDPSetTextureImage(pkt, fmt, 2, 1, timg); \
    gDPSetTile(pkt, fmt, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); \
    gDPNoParam(pkt, 0xE6); \
    gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 1) >> 1) - 1, CALC_DXT(width, 1)); \
    gDPNoParam(pkt, 0xE7); \
    gDPSetTile(pkt, fmt, 1, (((width) * 1) + 7) >> 3, 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); \
    gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); \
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

f32 func_80034EF0(f32);
f32 func_80036460(f32);
s32 func_801108A8_ovl2(s32, u8 **, u8 **);
void func_80112960_ovl2(Gfx **, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_12E2A8[];
extern u8 D_12E360[];
extern u8 D_F3748[];
extern u8 D_F3780[];

/* func_80115598_ovl2 - name: drawPictureColumn(gfx, picture)
 *
 * Draws picture 0xD9 as a line of ten strips of 128 by 16 texels along the angle +0xEE through (+0xE0, +0xE2), and
 * picture 0xDA in red at the centre.
 */
void func_80115598_ovl2(Gfx **arg0, Unk80115598 *arg1) {
    s32 pad[8];
    u8 *img;
    u8 *pal;
    Gfx *g = *arg0;
    s32 i;
    s32 n;
    s32 x;
    s32 y;
    f32 r;
    s32 w;
    s32 h;

    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
    GW(g++, 0xDE000000, D_12E2A8);
    if (func_801108A8_ovl2(0xD9, &img, &pal) != 0) {
        GW(g++, 0xFB000000, 0xFFFFFFFF);
        GW(g++, 0xFA000000, 0xFFFFFFFF);
        for (i = 0, n = 0, w = 0x100, h = 0x20; i < 11; i++) {
            if (i != 6) {
                gDPLoadTextureBlock_4b(g++, img + n * 0x400 - 0x80000000, 2, 128, 16, 0, 0, 0, 0, 0, 0, 0);
                r = i * 20 - 120;
                x = arg1->unkE0 + r * func_80036460(arg1->unkEE * (3.14159 / 1800)) * 2.0f * 1.5f;
                y = arg1->unkE2 + r * func_80034EF0(arg1->unkEE * (3.14159 / 1800)) * 2.0f;
                func_80112960_ovl2(&g, x, y, arg1->unkEE, w, h, 0x80, 0x10);
                n++;
            }
        }
    }
    if (func_801108A8_ovl2(0xDA, &img, &pal) != 0) {
        GW(g++, 0xFB000000, 0xFF0000FF);
        GW(g++, 0xFA000000, 0xFF0000FF);
        gDPLoadTextureBlock_4b(g++, img - 0x80000000, 2, 128, 32, 0, 0, 0, 0, 0, 0, 0);
        func_80112960_ovl2(&g, arg1->unkE0, arg1->unkE2, arg1->unkEE, 0x100, 0x40, 0x80, 0x20);
    }
    GW(g++, 0xDE000000, D_12E360);
    *arg0 = g;
}
