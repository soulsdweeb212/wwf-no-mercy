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
} Unk801132F4;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk801132F4, unkDC) == offsetof(ScenePicture, unkDC) &&
                   offsetof(Unk801132F4, unkE0) == offsetof(ScenePicture, unkE0) &&
                   offsetof(Unk801132F4, unkE2) == offsetof(ScenePicture, unkE2) &&
                   offsetof(Unk801132F4, unkE4) == offsetof(ScenePicture, unkE4) &&
                   offsetof(Unk801132F4, unkE6) == offsetof(ScenePicture, unkE6) &&
                   offsetof(Unk801132F4, unkEC) == offsetof(ScenePicture, unkEC) &&
                   offsetof(Unk801132F4, unkEE) == offsetof(ScenePicture, unkEE),
               "Unk801132F4 is this file's view of ScenePicture");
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

f32 func_80034EF0(f32);
f32 func_80036460(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801108A8_ovl2 and the lists by their own addresses */
s32 func_801108A8_ovl2(s32, u8 **, u8 **);
extern u8 D_12E2A8[];
extern u8 D_12E360[];
extern u8 D_131398[];
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_801132F4_ovl2 - name: drawPictureRing(gfx, picture)
 *
 * Draws a scene picture as a ring of 30 segments around (+0xE0, +0xE2), turned by +0xEE (tenths of a degree), each
 * segment showing a tenth of the texture's rows, with radii of 104 and 128 scaled by +0xE4.
 */
void func_801132F4_ovl2(Gfx **arg0, Unk801132F4 *arg1) {
    Gfx *g = *arg0;
    s32 x[4];
    s32 y[4];
    u8 *img;
#ifdef TARGET_PC
    /* PC: func_801108A8_ovl2 gives the palette as 16-bit entries (port_decls.h). */
    u16 *pal;
#else
    u8 *pal;
#endif
    f32 s;
    f32 c;
    s32 i;

    if (func_801108A8_ovl2(arg1->unkDC->unk0, &img, &pal) != 0) {
#ifdef TARGET_PC
        /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
        port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
        port_dl_write_addr(g++, 0xDE000000, D_80131398); /* DL: call the list D_80131398 */
        port_dl_write_addr(g++, 0xDE000000, D_8012E2A8); /* DL: call the list D_8012E2A8 */
#else
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_F3748);
        GW(g++, 0xDE000000, D_131398);
        GW(g++, 0xDE000000, D_12E2A8);
#endif
        GW(g++, 0xFB000000, 0xFFFFFFFF);
        GW(g++, 0xFA000000, 0xFFFFFFFF);
        s = func_80036460(arg1->unkEE * (3.14159 / 1800));
        c = func_80034EF0(arg1->unkEE * (3.14159 / 1800));
        x[2] = arg1->unkE0 + s * (arg1->unkE4 * 104.0f) * (1.5f / 256.0f);
        x[3] = arg1->unkE0 + s * (arg1->unkE4 * 128.0f) * (1.5f / 256.0f);
        y[2] = arg1->unkE2 + c * (arg1->unkE4 * 104.0f) * (1.0f / 256.0f);
        y[3] = arg1->unkE2 + c * (arg1->unkE4 * 128.0f) * (1.0f / 256.0f);
        for (i = 0; i < 30; i++) {
            x[0] = x[2];
            x[1] = x[3];
            y[0] = y[2];
            y[1] = y[3];
            s = func_80036460((arg1->unkEE + (i + 1) * 120) * (3.14159 / 1800));
            c = func_80034EF0((arg1->unkEE + (i + 1) * 120) * (3.14159 / 1800));
            x[2] = arg1->unkE0 + s * (arg1->unkE4 * 104.0f) * (1.5f / 256.0f);
            x[3] = arg1->unkE0 + s * (arg1->unkE4 * 128.0f) * (1.5f / 256.0f);
            y[2] = arg1->unkE2 + c * (arg1->unkE4 * 104.0f) * (1.0f / 256.0f);
            y[3] = arg1->unkE2 + c * (arg1->unkE4 * 128.0f) * (1.0f / 256.0f);
#ifdef TARGET_PC
            /* PC: the address of the tenth of the texels for this step goes into the command (DL_ADDR), where the N64
             * writes its physical address. */
            gDPLoadTextureBlock_4b(g++, DL_ADDR(img + arg1->unkDC->unk2 * arg1->unkDC->unk4 * (i % 10) / 20), 2, arg1->unkDC->unk2, arg1->unkDC->unk4 / 10, 0, 0, 0, 0, 0, 0, 0);
#else
            gDPLoadTextureBlock_4b(g++, img + arg1->unkDC->unk2 * arg1->unkDC->unk4 * (i % 10) / 20 - 0x80000000, 2, arg1->unkDC->unk2, arg1->unkDC->unk4 / 10, 0, 0, 0, 0, 0, 0, 0);
#endif
            GW(g++, 0x02180000, VXY(x[0], y[0]));
            GW(g++, 0x02180002, VXY(x[1], y[1]));
            GW(g++, 0x02180004, VXY(x[2], y[2]));
            GW(g++, 0x02180006, VXY(x[3], y[3]));
            GW(g++, 0x02140000, VST(arg1->unkDC->unk2, 0));
            GW(g++, 0x02140002, 0);
            GW(g++, 0x02140004, VST(arg1->unkDC->unk2, arg1->unkDC->unk4 / 10));
            GW(g++, 0x02140006, VST(0, arg1->unkDC->unk4 / 10));
            GW(g++, 0x07000206, 0x604);
        }
#ifdef TARGET_PC
        /* PC: the lists by their PC addresses, as above. */
        port_dl_write_addr(g++, 0xDE000000, D_8012E360); /* DL: call the list D_8012E360 */
#else
        GW(g++, 0xDE000000, D_12E360);
#endif
    }
    *arg0 = g;
}
