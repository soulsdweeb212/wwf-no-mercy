#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    u8 pad0[8];
    u8 unk8;
} Tex;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define gDPWords(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#ifdef TARGET_PC
/* PC: the texture's address goes into the command whole: the calls below pass DL_ADDR's value (port.h), which a u32
 * cast would cut. */
#define gDPSetTextureImage(pkt, f, s, w, i) gDPWords(pkt, _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), (uintptr_t)(i))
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

void func_800DB0D0_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E1448_ovl1 */
void func_800E1448_ovl1(Gfx **, u8 *, s32, s32, s32, s32, s32, s32, s32);
#endif

/* func_801085AC_ovl2 - name: drawFullScreenPicture(gfx, picture, texels, palette)
 *
 * Draws a 64x64 picture stretched over the whole screen (480 x 240): an 8-bit one in four bands of 16 rows
 * (func_800E1448_ovl1), a 4-bit one in one load; each band or the whole as one rectangle (func_800DB0D0_ovl1).
 */
#ifdef TARGET_PC
/* PC: the picture is overlay 1's MenuPicture (port_decls.h), and its texels and palette come as the pointers that
 * func_800E0680_ovl1 gives; each address goes into the commands through DL_ADDR, where the N64 writes the address
 * minus 0x80000000. */
void func_801085AC_ovl2(Gfx **arg0, MenuPicture *picture, u8 *texels, u16 *palette) {
    Gfx *g = *arg0;
    s32 i;
    s32 y;

    if (picture->bitsPerTexel == 8) {
        gDPLoadTLUT(g++, 255, DL_ADDR(palette));
        for (i = 0; i < 4; i++) {
            y = i * 16 - (i != 0);
            func_800E1448_ovl1(&g, texels, 1, 0x40, 0x40, 0, y, 0x3F, y + 0x10 + (i < 3));
            func_800DB0D0_ovl1(&g, 0, 0, i * 60, 0x1E0, (i + 1) * 60, 0, i * 16, 0x3F, i * 16 + 0x10);
            gDPWords(g++, 0x07000206, 0x604);
        }
    } else {
        gDPLoadTLUT(g++, 15, DL_ADDR(palette));
        gDPLoadTextureBlock_4b(g++, DL_ADDR(texels), 2, 64, 64, 0, 0, 0, 0, 0, 0, 0);
        func_800DB0D0_ovl1(&g, 0, 0, 0, 0x1E0, 0xF0, 0, 0, 0x3F, 0x3F);
        gDPWords(g++, 0x07000206, 0x604);
    }
    *arg0 = g;
}
#else
void func_801085AC_ovl2(Gfx **arg0, Tex *arg1, u8 *arg2, u8 *arg3) {
    Gfx *g = *arg0;
    s32 i;
    s32 y;

    if (arg1->unk8 == 8) {
        gDPLoadTLUT(g++, 255, arg3 - 0x80000000);
        for (i = 0; i < 4; i++) {
            y = i * 16 - (i != 0);
            func_800E1448_ovl1(&g, arg2, 1, 0x40, 0x40, 0, y, 0x3F, y + 0x10 + (i < 3));
            func_800DB0D0_ovl1(&g, 0, 0, i * 60, 0x1E0, (i + 1) * 60, 0, i * 16, 0x3F, i * 16 + 0x10);
            gDPWords(g++, 0x07000206, 0x604);
        }
    } else {
        gDPLoadTLUT(g++, 15, arg3 - 0x80000000);
        gDPLoadTextureBlock_4b(g++, arg2 - 0x80000000, 2, 64, 64, 0, 0, 0, 0, 0, 0, 0);
        func_800DB0D0_ovl1(&g, 0, 0, 0, 0x1E0, 0xF0, 0, 0, 0x3F, 0x3F);
        gDPWords(g++, 0x07000206, 0x604);
    }
    *arg0 = g;
}
#endif
