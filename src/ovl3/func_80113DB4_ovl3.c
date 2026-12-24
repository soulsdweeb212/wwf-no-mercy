#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    u8 pad0[0x10];
} Vtx;

#ifdef TARGET_PC
/* PC: the picture's header is port_decls.h's MenuPicture (width at +4, height at +6). */
typedef MenuPicture Tex;
#else
typedef struct {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
} Tex;
#endif

#ifdef TARGET_PC
/* PC: a palette of overlay 1's table D_800F39C0 as its 0x20 bytes, so that tools/port_data.py keeps the table in the
 * N64's byte order, as LibUltraShip reads palettes (a u16 view would turn each entry into the PC's order: the IA16
 * glows then lost their soft edge). */
typedef struct {
    u8 unk0[0x20];
} Pal;
#else
typedef struct {
    u16 unk0[16];
} Pal;
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define gDPWords(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#ifdef TARGET_PC
/* PC: the image's address goes into the command whole, through port.h's port_dl_write_addr; the calls pass a pointer. */
#define gDPSetTextureImage(pkt, f, s, w, i) \
    port_dl_write_addr((Gfx *)(pkt), _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), i)
#else
#define gDPSetTextureImage(pkt, f, s, w, i) gDPWords(pkt, _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), (u32)(i))
#endif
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

#define GW(pkt, a, b) gDPWords(pkt, (u32)(a), (u32)(b))
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))

extern Pal D_800F39C0[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0680_ovl1 */
Tex *func_800E0680_ovl1(s32, u8 **, u16 **);
#endif
s32 func_800DE954_ovl1(u16 *, s32, f32);
void func_800DE8F8_ovl1(Vtx *, s32);
void func_80113D98_ovl3(Vtx *, u8);

/* func_80113DB4_ovl3 - name: drawPictureQuad(gfx, vtx, id, palette, x0, y0, x1, y1, shade, alpha)
 *
 * Draws picture id (4-bit, func_800E0680_ovl1) on the four vertices vtx between (x0, y0) and (x1, y1), with palette
 * row palette of D_800F39C0 and shade and alpha set into the vertices first (func_800DE8F8_ovl1, func_80113D98_ovl3).
 * Draws nothing for a missing picture.
 *
 * Worth knowing:
 *   - It calls func_800DE954_ovl1 on the picture's palette with 0 as its second argument, so the palette is not
 *     changed, and drops the answer: no effect (the scale 1/3, 1/2 for picture 0x45A1, goes unused).
 */
void func_80113DB4_ovl3(Gfx **arg0, Vtx *arg1, u16 arg2, s32 arg3, s32 x0, s32 y0, s32 x1, s32 y1, s32 arg8, u8 alpha) {
    s32 x[4]; /* x and y are not used; the ROM keeps their 0x20 bytes of stack */
    s32 y[4];
    Gfx *g = *arg0;
    u8 *img;
    u16 *pal;
    Tex *tex;
    f32 scale;

    tex = func_800E0680_ovl1(arg2, &img, &pal);
    if (tex == NULL) {
        *arg0 = g;
        return;
    }
    GW(g++, 0xE3000A01, 0);
    GW(g++, 0xE3000C00, 0x80000);
    GW(g++, 0xFC40C281, 0xFF87FFFF);
    GW(g++, 0xE200001C, 0x504240);
    scale = 0.3333f;
    if (arg2 == 0x45A1) {
        scale = 0.5f;
    }
    func_800DE954_ovl1(pal, 0, scale);
    func_800DE8F8_ovl1(arg1, arg8);
    func_80113D98_ovl3(arg1, alpha);
    GW(g++, 0xE3001001, 0xC000);
    gDPLoadTLUT(g++, 15, &D_800F39C0[arg3]);
#ifdef TARGET_PC
    /* PC: the picture's size by its MenuPicture names; the vertices' address through port.h's port_dl_write_addr. */
    gDPLoadTextureBlock_4b(g++, img, 3, tex->width, tex->height, 0, 2, 2, 0, 0, 0, 0);
    port_dl_write_addr(g++, 0x01004008, arg1); /* VTX: load the 4 vertices at arg1 */
    GW(g++, 0x02180000, VXY(x0, y0));
    GW(g++, 0x02180002, VXY(x1, y0));
    GW(g++, 0x02180004, VXY(x0, y1));
    GW(g++, 0x02180006, VXY(x1, y1));
    GW(g++, 0x02140000, 0);
    GW(g++, 0x02140002, tex->width << 21);
    GW(g++, 0x02140004, (u32)(tex->height << 21) >> 16);
    GW(g++, 0x02140006, ((u32)(tex->height << 21) >> 16) | (tex->width << 21));
#else
    gDPLoadTextureBlock_4b(g++, img, 3, tex->unk4, tex->unk6, 0, 2, 2, 0, 0, 0, 0);
    GW(g++, 0x01004008, arg1);
    GW(g++, 0x02180000, VXY(x0, y0));
    GW(g++, 0x02180002, VXY(x1, y0));
    GW(g++, 0x02180004, VXY(x0, y1));
    GW(g++, 0x02180006, VXY(x1, y1));
    GW(g++, 0x02140000, 0);
    GW(g++, 0x02140002, tex->unk4 << 21);
    GW(g++, 0x02140004, (u32)(tex->unk6 << 21) >> 16);
    GW(g++, 0x02140006, ((u32)(tex->unk6 << 21) >> 16) | (tex->unk4 << 21));
#endif
    GW(g++, 0x07000206, 0x604);
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
}
