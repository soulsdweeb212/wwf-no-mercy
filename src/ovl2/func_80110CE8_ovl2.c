#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: the picture's header is port_decls.h's MenuPicture (width at +4, height at +6, bits per texel at +8). */
typedef MenuPicture Tex;
#else
typedef struct {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define gDPWords(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#ifdef TARGET_PC
/* PC: the image's address goes into the command word whole: the callers pass DL_ADDR (port.h), which a u32 cast
 * would cut to 32 bits. */
#define gDPSetTextureImage(pkt, f, s, w, i) gDPWords(pkt, _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), (i))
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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801108A8_ovl2 */
Tex *func_801108A8_ovl2(s32, u8 **, u8 **);
#endif

/* func_80110CE8_ovl2 - name: openingLoadPictureWrapped(gfx, id, cms, cmt, masks, maskt)
 *
 * The same as func_801108F8_ovl2, with the texture's clamp/mirror flags and masks for s and t, so that the picture
 * can repeat across a larger rectangle (func_801125E8_ovl2 and func_80116ADC_ovl2 pass masks of 6, 64 texels).
 */
Tex *func_80110CE8_ovl2(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Gfx *g = *arg0;
    u8 *img;
#ifdef TARGET_PC
    /* PC: func_801108A8_ovl2 gives the palette as 16-bit entries (port_decls.h). */
    u16 *pal;
#else
    u8 *pal;
#endif
    Tex *p = func_801108A8_ovl2(arg1, &img, &pal);

    if (p == NULL) {
        return NULL;
    }
#ifdef TARGET_PC
    /* PC: the palette and the texels go into the commands by their addresses (DL_ADDR), where the N64 writes their
     * physical addresses; the picture's numbers are read by their MenuPicture names. */
    if (p->bitsPerTexel == 8) {
        gDPLoadTLUT(g++, 255, DL_ADDR(pal));
        gDPLoadTextureBlock_8b(g++, DL_ADDR(img), 2, p->width, p->height, 0, arg2, arg3, arg4, arg5, 0, 0);
    } else {
        gDPLoadTLUT(g++, 15, DL_ADDR(pal));
        gDPLoadTextureBlock_4b(g++, DL_ADDR(img), 2, p->width, p->height, 0, arg2, arg3, arg4, arg5, 0, 0);
    }
#else
    if (p->unk8 == 8) {
        gDPLoadTLUT(g++, 255, pal - 0x80000000);
        gDPLoadTextureBlock_8b(g++, img - 0x80000000, 2, p->unk4, p->unk6, 0, arg2, arg3, arg4, arg5, 0, 0);
    } else {
        gDPLoadTLUT(g++, 15, pal - 0x80000000);
        gDPLoadTextureBlock_4b(g++, img - 0x80000000, 2, p->unk4, p->unk6, 0, arg2, arg3, arg4, arg5, 0, 0);
    }
#endif
    *arg0 = g;
    return p;
}
