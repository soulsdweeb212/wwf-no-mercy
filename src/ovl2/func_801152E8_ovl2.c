#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
#ifdef TARGET_PC
    /* PC: the record is port_decls.h's ScenePicture, whose node is longer on the PC: the fields below lie further on. */
    u8 pad0[SCENE_PICTURE_PC_OFFSET(0xE0)];
#else
    u8 pad0[0xE0];
#endif
    s16 unkE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
} Unk801152E8;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk801152E8, unkE0) == offsetof(ScenePicture, unkE0) &&
                   offsetof(Unk801152E8, unkE2) == offsetof(ScenePicture, unkE2) &&
                   offsetof(Unk801152E8, unkE4) == offsetof(ScenePicture, unkE4) &&
                   offsetof(Unk801152E8, unkE6) == offsetof(ScenePicture, unkE6),
               "Unk801152E8 is this file's view of ScenePicture");
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define gDPWords(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#ifdef TARGET_PC
/* PC: gDPAddrWords writes a command whose second word is an address, whole (DL_ADDR, port.h), where the N64
 * writes it through gDPWords with a u32 cast. */
#define gDPAddrWords(pkt, a, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = DL_ADDR(p); }
#endif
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

f32 func_80034EF0(f32);
f32 func_80036460(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801108A8_ovl2 */
s32 func_801108A8_ovl2(s32, u8 **, s32 *);
#endif
void func_80112960_ovl2(Gfx **, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares the lists by their own addresses (D_800F3748, ...) */
extern u8 D_12E2A8[];
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_801152E8_ovl2 - name: drawPictureSpiral(gfx, picture)
 *
 * Draws picture 0xEC +0xE6 times along a spiral around (+0xE0, +0xE2): each copy turned a little further and a step
 * closer to the centre.
 */
void func_801152E8_ovl2(Gfx **arg0, Unk801152E8 *arg1) {
    u8 *tex;
#ifdef TARGET_PC
    /* PC: func_801108A8_ovl2 gives the palette's address (16-bit entries, port_decls.h), which the N64 keeps in an s32.
     * */
    u16 *pal;
#else
    s32 pal;
#endif
    Gfx *g = *arg0;
    s32 i;
    s32 ang;
    s32 r;
    s32 x;
    f32 a;

    if (func_801108A8_ovl2(0xEC, &tex, &pal) != 0) {
#ifdef TARGET_PC
        /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
        gDPAddrWords(g++, 0xDE000000, D_800F3780);
        gDPAddrWords(g++, 0xDE000000, D_800F3748);
        gDPAddrWords(g++, 0xDE000000, D_8012E2A8);
#else
        gDPWords(g++, 0xDE000000, (u32)D_F3780);
        gDPWords(g++, 0xDE000000, (u32)D_F3748);
        gDPWords(g++, 0xDE000000, (u32)D_12E2A8);
#endif
        gDPWords(g++, 0xFB000000, 0xFFFFFFFF);
        gDPWords(g++, 0xFA000000, 0xFFFFFFFF);
#ifdef TARGET_PC
        /* PC: the texels' address goes into the command (DL_ADDR), where the N64 writes their physical address. */
        gDPLoadTextureBlock_4b(g++, DL_ADDR(tex), 2, 64, 32, 0, 0, 0, 0, 0, 0, 0);
#else
        gDPLoadTextureBlock_4b(g++, tex - 0x80000000, 2, 64, 32, 0, 0, 0, 0, 0, 0, 0);
#endif
        r = 0xA0;
        ang = 0;
        for (i = 0; i < arg1->unkE6; i++) {
            a = ang * (3.14159 / 1800);
            x = arg1->unkE0 + r * func_80036460(a) * 1.5f;
            func_80112960_ovl2(&g, x, arg1->unkE2 + r * func_80034EF0(a), ang, 0x40, 0x20, 0x40, 0x20);
            ang += 0x41E;
            r--;
        }
    }
    *arg0 = g;
}
