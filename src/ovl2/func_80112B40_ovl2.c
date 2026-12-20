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
} Unk80112B40;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk80112B40, unkDC) == offsetof(ScenePicture, unkDC) &&
                   offsetof(Unk80112B40, unkE0) == offsetof(ScenePicture, unkE0) &&
                   offsetof(Unk80112B40, unkE2) == offsetof(ScenePicture, unkE2) &&
                   offsetof(Unk80112B40, unkE4) == offsetof(ScenePicture, unkE4) &&
                   offsetof(Unk80112B40, unkE6) == offsetof(ScenePicture, unkE6) &&
                   offsetof(Unk80112B40, unkEC) == offsetof(ScenePicture, unkEC) &&
                   offsetof(Unk80112B40, unkEE) == offsetof(ScenePicture, unkEE),
               "Unk80112B40 is this file's view of ScenePicture");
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

void func_80112960_ovl2(Gfx **, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80110820_ovl2 and the lists by their own addresses */
u8 *func_80110820_ovl2(s32);
extern u8 D_12E2A8[];
extern u8 D_12E360[];
extern u8 D_131398[];
extern u8 D_F36C8[];
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_80112B40_ovl2 - name: drawPictureTrail(gfx, picture)
 *
 * Draws a scene picture's resource five times, from transparent to opaque, each a little larger in one direction
 * (+0xEC bit 14 picks height or width, its low 12 bits how much), in black, red or white (flags 0x2000 and 0x4000 of
 * its info record's +0x0A).
 *
 * Worth knowing:
 *   - The texels start 0x30 bytes into the resource: after the 16-byte header and a palette of 16 colours.
 */
void func_80112B40_ovl2(Gfx **arg0, Unk80112B40 *arg1) {
    s32 pad[8];
    Gfx *g = *arg0;
    u8 *tex = func_80110820_ovl2(arg1->unkDC->unk0);
    s32 r;
    s32 gr;
    s32 b;
    s32 n;
    s32 w;
    s32 h;
    s32 i;

    if (tex != NULL) {
        if (arg1->unkDC->unkA & 0x2000) {
            r = gr = b = 0;
        } else if (arg1->unkDC->unkA & 0x4000) {
            r = 0xFF;
            gr = b = 0;
        } else {
            r = gr = b = 0xFF;
        }
#ifdef TARGET_PC
        /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
        port_dl_write_addr(g++, 0xDE000000, D_800F36C8); /* DL: call the list D_800F36C8 */
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
        port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
        port_dl_write_addr(g++, 0xDE000000, D_80131398); /* DL: call the list D_80131398 */
        port_dl_write_addr(g++, 0xDE000000, D_8012E2A8); /* DL: call the list D_8012E2A8 */
#else
        GW(g++, 0xDE000000, D_F36C8);
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_F3748);
        GW(g++, 0xDE000000, D_131398);
        GW(g++, 0xDE000000, D_12E2A8);
#endif
        GW(g++, 0xFB000000, (r << 24) | (gr << 16) | (b << 8) | 0xFF);
#ifdef TARGET_PC
        /* PC: the texels' address goes into the command (DL_ADDR), where the N64 writes their physical address
         * (tex + 0x80000030 wraps to it). They follow the picture's 16-byte header and its 16 colours. */
        gDPLoadTextureBlock_4b(g++, DL_ADDR(tex + 0x30), 2, arg1->unkDC->unk2, arg1->unkDC->unk4, 0, 0, 0, 0, 0, 0, 0);
#else
        gDPLoadTextureBlock_4b(g++, tex + 0x80000030, 2, arg1->unkDC->unk2, arg1->unkDC->unk4, 0, 0, 0, 0, 0, 0, 0);
#endif
        n = arg1->unkEC & 0xFFF;
        if (arg1->unkEC & 0x4000) {
            h = arg1->unkDC->unk8 * arg1->unkE4 / 512;
        } else {
            w = arg1->unkDC->unk6 * arg1->unkE4 / 512;
        }
        for (i = 4; i >= 0; i--) {
            GW(g++, 0xFA000000, (r << 24) | (gr << 16) | (b << 8) | (((u32)(0xFF - i * 32) & 0xFF) << 0));
            if (arg1->unkEC & 0x4000) {
                w = (arg1->unkDC->unk6 + n * i / 16) * arg1->unkE4 / 256;
            } else {
                h = (arg1->unkDC->unk8 + n * i / 16) * arg1->unkE4 / 256;
            }
            func_80112960_ovl2(&g, arg1->unkE0, arg1->unkE2, arg1->unkEE, w, h, arg1->unkDC->unk2, arg1->unkDC->unk4);
        }
#ifdef TARGET_PC
        /* PC: the list by its PC address, as above. */
        port_dl_write_addr(g++, 0xDE000000, D_8012E360); /* DL: call the list D_8012E360 */
#else
        GW(g++, 0xDE000000, D_12E360);
#endif
        *arg0 = g;
    }
}
