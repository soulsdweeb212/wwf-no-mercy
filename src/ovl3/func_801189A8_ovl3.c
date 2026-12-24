#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define gDPNoParam(pkt, c) GW(pkt, _SHIFTL(c, 24, 8), 0)
#define gDPPipeSync(pkt) gDPNoParam(pkt, 0xE7)
#define gDPLoadSync(pkt) gDPNoParam(pkt, 0xE6)
#define gDPTileSync(pkt) gDPNoParam(pkt, 0xE8)
#ifdef TARGET_PC
/* PC: the image's address goes into the command whole, through port.h's port_dl_write_addr; the calls pass a pointer. */
#define gDPSetTextureImage(pkt, f, s, w, i) \
    port_dl_write_addr((Gfx *)(pkt), _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), i)
#else
#define gDPSetTextureImage(pkt, f, s, w, i) \
    GW(pkt, _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), i)
#endif
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) \
    GW(pkt, _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9), \
        _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | \
        _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4))
#define gDPLoadTLUTCmd(pkt, tile, count) GW(pkt, _SHIFTL(0xF0, 24, 8), _SHIFTL(tile, 24, 3) | _SHIFTL(count, 14, 10))
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) \
    GW(pkt, _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
        _SHIFTL(tile, 24, 3) | _SHIFTL((MIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12))
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) \
    GW(pkt, _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
        _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12))
#define TXL2WORDS_4b(txls) MAX(1, ((txls) / 16))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define gDPLoadTLUT(pkt, count, dram) \
    { \
        gDPSetTextureImage(pkt, 0, 2, 1, dram); \
        gDPTileSync(pkt); \
        gDPSetTile(pkt, 0, 0, 0, 256, 7, 0, 0, 0, 0, 0, 0, 0); \
        gDPLoadSync(pkt); \
        gDPLoadTLUTCmd(pkt, 7, (count)-1); \
        gDPPipeSync(pkt); \
    }
#define gDPLoadTextureBlock_4b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) \
    { \
        gDPSetTextureImage(pkt, fmt, 2, 1, timg); \
        gDPSetTile(pkt, fmt, 2, 0, 0, 7, pal, cmt, maskt, shiftt, cms, masks, shifts); \
        gDPLoadSync(pkt); \
        gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); \
        gDPPipeSync(pkt); \
        gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); \
        gDPSetTileSize(pkt, 0, 0, 0, ((width)-1) << 2, ((height)-1) << 2); \
    }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))

typedef struct {
    s16 x0, y0;
    s16 x1, y1;
} Box;

typedef struct {
    s16 s0, t0;
    s16 s1, t1;
} TexBox;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0680_ovl1 and the list D_8014A3B8 */
s32 func_800E0680_ovl1(s32, s32 *, s32 *);
extern u8 D_14A3B8[];
#endif
extern u8 D_8014A2A0[];
extern u16 D_8014A62C[];
extern Box D_8014A638[];
extern TexBox D_8014A660[];

/* func_801189A8_ovl3 - name: drawFiveChoices(gfx, chosen)
 *
 * Draws the five 4-bit pictures of D_8014A62C at the boxes D_8014A638 (texture boxes D_8014A660): the first three
 * 0x80 by 0x20 texels, the last two 0x10 by 0x10. Pictures 0 to 2 are drawn at full opacity when they are `chosen`,
 * at half (0x80) otherwise; 3 and 4 always at full. chosen < 0 draws all five at half.
 *
 * Worth knowing:
 *   - It calls the list D_14A3B8 first, as func_8011851C_ovl3 does, and draws with the vertices at D_8014A2A0.
 *   - That the pictures are choices is inferred from the opacity.
 */
void func_801189A8_ovl3(Gfx **arg0, s32 arg1) {
#ifdef TARGET_PC
    /* PC: the picture's texels and palette, as func_800E0680_ovl1 finds them, are pointers. */
    u8 *tex;
    u16 *pal;
#else
    s32 tex;
    s32 pal;
#endif
    Gfx *g = *arg0;
    Box *p;
    TexBox *q;
    s32 i;
    s32 w;
    s32 h;

#ifdef TARGET_PC
    /* PC: the list's address through port.h's port_dl_write_addr; the N64 writes its physical address D_14A3B8. */
    port_dl_write_addr(g++, 0xDE000000, D_8014A3B8); /* DL: call the list D_8014A3B8 */
#else
    GW(g++, 0xDE000000, D_14A3B8);
#endif
    for (i = 0; i < 5; i++) {
        if (func_800E0680_ovl1(D_8014A62C[i], &tex, &pal) != 0) {
            if (arg1 < 0) {
                GW(g++, 0xFA000000, 0x80);
            } else if (i == arg1 || i >= 3) {
                GW(g++, 0xFA000000, 0xFF);
            } else {
                GW(g++, 0xFA000000, 0x80);
            }
            gDPLoadTLUT(g++, 16, pal);
            if (i < 3) {
                w = 0x80;
                h = 0x20;
            } else {
                w = 0x10;
                h = 0x10;
            }
            gDPLoadTextureBlock_4b(g++, tex, 2, w, h, 0, 2, 2, 0, 0, 0, 0);
            gDPPipeSync(g++);
#ifdef TARGET_PC
            /* PC: the vertices' address through port.h's port_dl_write_addr. */
            port_dl_write_addr(g++, 0x01004008, D_8014A2A0); /* VTX: load the 4 vertices at D_8014A2A0 */
#else
            GW(g++, 0x01004008, D_8014A2A0);
#endif
            p = &D_8014A638[i];
            if (i < 3) {
                q = &D_8014A660[0];
            } else {
                q = &D_8014A660[1];
            }
            GW(g++, 0x02180000, VXY(p->x0, p->y0));
            GW(g++, 0x02180002, VXY(p->x1, p->y0));
            GW(g++, 0x02180004, VXY(p->x0, p->y1));
            GW(g++, 0x02180006, VXY(p->x1, p->y1));
            GW(g++, 0x02140000, VST(q->s0, q->t0));
            GW(g++, 0x02140002, VST(q->s1, q->t0));
            GW(g++, 0x02140004, VST(q->s0, q->t1));
            GW(g++, 0x02140006, VST(q->s1, q->t1));
            GW(g++, 0x07000206, 0x604);
        }
    }
    *arg0 = g;
}
