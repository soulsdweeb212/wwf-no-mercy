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
} Unk80113DE0;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk80113DE0, unkDC) == offsetof(ScenePicture, unkDC) &&
                   offsetof(Unk80113DE0, unkE0) == offsetof(ScenePicture, unkE0) &&
                   offsetof(Unk80113DE0, unkE2) == offsetof(ScenePicture, unkE2) &&
                   offsetof(Unk80113DE0, unkE4) == offsetof(ScenePicture, unkE4) &&
                   offsetof(Unk80113DE0, unkE6) == offsetof(ScenePicture, unkE6) &&
                   offsetof(Unk80113DE0, unkEC) == offsetof(ScenePicture, unkEC) &&
                   offsetof(Unk80113DE0, unkEE) == offsetof(ScenePicture, unkEE),
               "Unk80113DE0 is this file's view of ScenePicture");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))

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

void func_800DB9E8_ovl1(Gfx **, u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801108A8_ovl2 */
s32 func_801108A8_ovl2(s32, u8 **, u8 **);
#endif
void func_80112960_ovl2(Gfx **, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares the lists by their own addresses (D_800F3748, ...) */
extern u8 D_12E248[];
extern u8 D_12E360[];
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_80113DE0_ovl2 - name: drawTitleLogo(gfx, picture)
 *
 * Draws the three parts of a logo: picture 0xE6 full screen (shaking by a few pixels on some frames of +0xE6), picture
 * 0xE5 growing in from +0xE4 with two turned copies (func_80112960_ovl2), and picture 0xE7 sweeping across in yellow
 * on red as +0xE6 advances (inferred: the title's shine).
 */
void func_80113DE0_ovl2(Gfx **arg0, Unk80113DE0 *arg1) {
    s32 pad[8];
    u8 *img;
#ifdef TARGET_PC
    /* PC: func_801108A8_ovl2 gives the palette as 16-bit entries (port_decls.h). */
    u16 *pal;
#else
    u8 *pal;
#endif
    Gfx *g = *arg0;
    s32 v;
    s32 w;
    s32 x;
    s32 y;
    s32 c;
    s32 t;

#ifdef TARGET_PC
    /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
    port_dl_write_addr(g++, 0xDE000000, D_8012E248); /* DL: call the list D_8012E248 */
#else
    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
    GW(g++, 0xDE000000, D_12E248);
#endif
    if (func_801108A8_ovl2(0xE6, &img, &pal) != 0) {
        v = arg1->unkE6 & 0x1F;
        if (v >= 5 && v < 8) {
            v = -2;
        } else if ((v >= 0x14 && v < 0x17) || (v >= 0x19 && v < 0x1C)) {
            v = 4;
        } else {
            v = 0;
        }
        func_800DB9E8_ovl1(&g, img, 0, v, 0, 0x80, 0x60, 0x1E0, 0xF0, 0x80);
    }
    if (func_801108A8_ovl2(0xE5, &img, &pal) != 0) {
#ifdef TARGET_PC
        /* PC: the texels' address goes into the command (DL_ADDR), where the N64 writes their physical address. */
        gDPLoadTextureBlock_4b(g++, DL_ADDR(img), 2, 128, 32, 0, 0, 0, 0, 0, 0, 0);
#else
        gDPLoadTextureBlock_4b(g++, img - 0x80000000, 2, 128, 32, 0, 0, 0, 0, 0, 0, 0);
#endif
        GW(g++, 0xFB000000, 0xFF);
        c = 0xFF - arg1->unkE4;
        w = 0x180 - arg1->unkE4;
        t = w * 192 / 256;
        x = (arg1->unkE6 & 0x10) ? 0x40 : 0x100 - t;
        t = w / 8;
        y = (arg1->unkE6 & 8) ? 0xA0 : 0xC0 - t;
        GW(g++, 0xFA000000, c & 0xFF);
        GW(g++, 0x02180000, VXY(x, y));
        GW(g++, 0x02180002, VXY(x + w * 192 / 256, y));
        GW(g++, 0x02180004, VXY(x, y + w / 8));
        GW(g++, 0x02180006, VXY(x + w * 192 / 256, y + w / 8));
        GW(g++, 0x02140000, VST(0, 0));
        GW(g++, 0x02140002, VST(128, 0));
        GW(g++, 0x02140004, VST(0, 32));
        GW(g++, 0x02140006, VST(128, 32));
        GW(g++, 0x07000206, 0x604);
        GW(g++, 0xFA000000, 0xFF);
        func_80112960_ovl2(&g, 0x168, 0x3C, arg1->unkEE, 0x80, 0x20, 0x80, 0x20);
        func_80112960_ovl2(&g, 0x178, 0x2C, arg1->unkEE, 0x100, 0x40, 0x80, 0x20);
    }
    if (func_801108A8_ovl2(0xE7, &img, &pal) != 0) {
        GW(g++, 0xFB000000, 0xFF0000FF);
        GW(g++, 0xFA000000, 0xFFFF00FF);
#ifdef TARGET_PC
        /* PC: the texels by their address, as above. */
        gDPLoadTextureBlock_4b(g++, DL_ADDR(img), 2, 128, 32, 0, 0, 0, 0, 0, 0, 0);
#else
        gDPLoadTextureBlock_4b(g++, img - 0x80000000, 2, 128, 32, 0, 0, 0, 0, 0, 0, 0);
#endif
        v = arg1->unkE6 * 6;
        if (v < 0xA0) {
            GW(g++, 0x02180000, VXY(240, 0));
            GW(g++, 0x02180002, VXY(480, 0));
            GW(g++, 0x02180004, VXY(240, 240));
            GW(g++, 0x02180006, VXY(480, 240));
            GW(g++, 0x02140000, VST(v - 0x20, 0));
            GW(g++, 0x02140002, VST(v + 0x20, 0));
            GW(g++, 0x02140004, VST(v - 0x20, 32));
            GW(g++, 0x02140006, VST(v + 0x20, 32));
            GW(g++, 0x07000206, 0x604);
        }
        if (v >= 0x20 && v < 0xC0) {
            GW(g++, 0x02180000, VXY(0, 0));
            GW(g++, 0x02180002, VXY(120, 0));
            GW(g++, 0x02180004, VXY(0, 240));
            GW(g++, 0x02180006, VXY(120, 240));
            GW(g++, 0x02140000, VST(v - 0x40, 0));
            GW(g++, 0x02140002, VST(v - 0x20, 0));
            GW(g++, 0x02140004, VST(v - 0x40, 32));
            GW(g++, 0x02140006, VST(v - 0x20, 32));
            GW(g++, 0x07000206, 0x604);
        }
        if (v >= 0x40) {
            GW(g++, 0x02180000, VXY(0, 0));
            GW(g++, 0x02180002, VXY(480, 0));
            GW(g++, 0x02180004, VXY(0, 240));
            GW(g++, 0x02180006, VXY(480, 240));
            GW(g++, 0x02140000, VST(v - 0x40, 0));
            GW(g++, 0x02140002, VST(v - 0xC0, 0));
            GW(g++, 0x02140004, VST(v - 0x40, 32));
            GW(g++, 0x02140006, VST(v - 0xC0, 32));
            GW(g++, 0x07000206, 0x604);
        }
    }
#ifdef TARGET_PC
    /* PC: the lists by their PC addresses, as above. */
    port_dl_write_addr(g++, 0xDE000000, D_8012E360); /* DL: call the list D_8012E360 */
#else
    GW(g++, 0xDE000000, D_12E360);
#endif
    *arg0 = g;
}
