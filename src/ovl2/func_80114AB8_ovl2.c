#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} Anim;

typedef struct {
#ifdef TARGET_PC
    /* PC: the record is port_decls.h's ScenePicture, whose node is longer on the PC: the fields below lie further on. */
    u8 pad0[SCENE_PICTURE_PC_OFFSET(0xDC)];
#else
    u8 pad0[0xDC];
#endif
    Anim *unkDC;
    s16 unkE0;
    s16 unkE2;
    u16 unkE4;
    s16 unkE6;
    u8 padE8[4];
    u16 unkEC;
    s16 unkEE;
} Unk80114AB8;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk80114AB8, unkDC) == offsetof(ScenePicture, unkDC) &&
                   offsetof(Unk80114AB8, unkE0) == offsetof(ScenePicture, unkE0) &&
                   offsetof(Unk80114AB8, unkE2) == offsetof(ScenePicture, unkE2) &&
                   offsetof(Unk80114AB8, unkE4) == offsetof(ScenePicture, unkE4) &&
                   offsetof(Unk80114AB8, unkE6) == offsetof(ScenePicture, unkE6) &&
                   offsetof(Unk80114AB8, unkEC) == offsetof(ScenePicture, unkEC) &&
                   offsetof(Unk80114AB8, unkEE) == offsetof(ScenePicture, unkEE),
               "Unk80114AB8 is this file's view of ScenePicture");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | (((u32)((x) * 4) & 0xFFFF) << 16))
#define VST(s, t) (((u32)((t) << 21) >> 16) | (((u32)((s) * 32) & 0xFFFF) << 16))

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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801108A8_ovl2 and the lists by their own addresses */
s32 func_801108A8_ovl2(s32, u8 **, u8 **);
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_80114AB8_ovl2 - name: drawPictureStrips(gfx, picture)
 *
 * During the first 0x20 steps of +0xE6, draws a scene picture three times across the screen in ten horizontal
 * strips, each strip's width opening and closing with +0xE6 (bit 4 mirrors it).
 */
void func_80114AB8_ovl2(Gfx **arg0, Unk80114AB8 *arg1) {
    Gfx *g = *arg0;
    u8 *img;
#ifdef TARGET_PC
    /* PC: func_801108A8_ovl2 gives the palette as 16-bit entries (port_decls.h). */
    u16 *pal;
#else
    u8 *pal;
#endif
    s32 x;
    s32 a;
    s32 b;
    s32 i;

    if (arg1->unkE6 < 0x20) {
        if (func_801108A8_ovl2(arg1->unkDC->unk0, &img, &pal) != 0) {
#ifdef TARGET_PC
            /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
            port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
            port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
#else
            GW(g++, 0xDE000000, D_F3780);
            GW(g++, 0xDE000000, D_F3748);
#endif
            GW(g++, 0xFA000000, 0xFF);
            GW(g++, 0xFB000000, 0);
#ifdef TARGET_PC
            /* PC: the palette's address goes into the command (DL_ADDR), where the N64 writes its physical address. */
            gDPLoadTLUT(g++, 15, DL_ADDR(pal));
#else
            gDPLoadTLUT(g++, 15, pal - 0x80000000);
#endif
            if (arg1->unkE6 & 8) {
                x = (arg1->unkDC->unk2 * (8 - (arg1->unkE6 & 7)) / 8) * 0x1E0 / 320;
            } else {
                x = (arg1->unkDC->unk2 * (arg1->unkE6 & 7) / 8) * 0x1E0 / 320;
            }
            if (arg1->unkE6 & 0x10) {
                a = arg1->unkDC->unk2;
                b = 0;
            } else {
                a = 0;
                b = arg1->unkDC->unk2;
            }
            for (i = 0; i < 10; i++) {
#ifdef TARGET_PC
                /* PC: the address of the tenth of the texels for this row goes into the command (DL_ADDR), where the
                 * N64 writes its physical address. */
                gDPLoadTextureBlock_4b(g++, DL_ADDR(img + arg1->unkDC->unk2 * arg1->unkDC->unk4 * i / 20), 2, arg1->unkDC->unk2, arg1->unkDC->unk4 / 10, 0, 0, 0, 0, 0, 0, 0);
#else
                gDPLoadTextureBlock_4b(g++, img + arg1->unkDC->unk2 * arg1->unkDC->unk4 * i / 20 - 0x80000000, 2, arg1->unkDC->unk2, arg1->unkDC->unk4 / 10, 0, 0, 0, 0, 0, 0, 0);
#endif
                GW(g++, 0x02180000, VXY((480 - x) / 2, i * 24));
                GW(g++, 0x02180002, VXY((x + 480) / 2, i * 24));
                GW(g++, 0x02180004, VXY((480 - x) / 2, (i + 1) * 24));
                GW(g++, 0x02180006, VXY((x + 480) / 2, (i + 1) * 24));
                GW(g++, 0x02140000, VST(a, 0));
                GW(g++, 0x02140002, VST(b, 0));
                GW(g++, 0x02140004, VST(a, arg1->unkDC->unk4 / 10));
                GW(g++, 0x02140006, VST(b, arg1->unkDC->unk4 / 10));
                GW(g++, 0x07000206, 0x604);
                GW(g++, 0x02180000, VXY((arg1->unkDC->unk2 * 3 + 480 - x) / 2, i * 24));
                GW(g++, 0x02180002, VXY((arg1->unkDC->unk2 * 3 + 480 + x) / 2, i * 24));
                GW(g++, 0x02180004, VXY((arg1->unkDC->unk2 * 3 + 480 - x) / 2, (i + 1) * 24));
                GW(g++, 0x02180006, VXY((arg1->unkDC->unk2 * 3 + 480 + x) / 2, (i + 1) * 24));
                GW(g++, 0x02140000, VST(b, 0));
                GW(g++, 0x02140002, VST(a, 0));
                GW(g++, 0x02140004, VST(b, arg1->unkDC->unk4 / 10));
                GW(g++, 0x02140006, VST(a, arg1->unkDC->unk4 / 10));
                GW(g++, 0x07000206, 0x604);
                GW(g++, 0x02180000, VXY(((480 - arg1->unkDC->unk2 * 3) + -x) / 2, i * 24));
                GW(g++, 0x02180002, VXY((480 - arg1->unkDC->unk2 * 3 + x) / 2, i * 24));
                GW(g++, 0x02180004, VXY(((480 - arg1->unkDC->unk2 * 3) + -x) / 2, (i + 1) * 24));
                GW(g++, 0x02180006, VXY((480 - arg1->unkDC->unk2 * 3 + x) / 2, (i + 1) * 24));
                GW(g++, 0x02140000, VST(b, 0));
                GW(g++, 0x02140002, VST(a, 0));
                GW(g++, 0x02140004, VST(b, arg1->unkDC->unk4 / 10));
                GW(g++, 0x02140006, VST(a, arg1->unkDC->unk4 / 10));
                GW(g++, 0x07000206, 0x604);
            }
        }
        *arg0 = g;
    }
}
