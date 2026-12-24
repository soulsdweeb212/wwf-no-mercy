#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
} Tex;

/* One piece of a picture; a list of them ends with id 0, whose x and y say where the text goes. */
typedef struct {
    u16 id;
    s16 s0;
    s16 t0;
    s16 s1;
    s16 t1;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} Part;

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
#ifdef TARGET_PC
/* PC: func_80107D84_ovl2 takes the two texts by their keys (MenuKey), as its PC definition does; port_decls.h declares
 * func_800DF3BC_ovl1. */
void func_80107D84_ovl2(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, MenuKey name, MenuKey secondName, s32 arg6,
                        s32 arg7);
#else
Tex *func_800DF3BC_ovl1(s32, s32);
void func_80107D84_ovl2(Gfx **, s32, s32, s32, s32, s32, s32, s32);
#endif
extern u8 D_800BD5A0;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80125150, a display list */
extern u8 D_80125150[];
#endif
extern Part *D_801254AC[];

/* func_80108038_ovl2 - name: drawWrestlerScreen(gfx, frameAndFlags, name, secondName)
 *
 * Draws the pieces of the current picture (D_801254AC[D_800BD5A0], a list that ends with id 0) around the middle of
 * the screen, faded in over 0x20 frames and out from frame 0x81 (the frame is the low byte of frameAndFlags), and then
 * the names under it (func_80107D84_ovl2).
 *
 * Worth knowing:
 *   - Each piece is a 4-bit picture of overlay 1 (func_800E0680_ovl1): its palette follows its 16-byte header,
 *     its texels the palette's 16 entries.
 */
#ifdef TARGET_PC
/* PC: the picture is overlay 1's MenuPicture (port_decls.h). Its 16-entry palette follows its 16-byte header and its
 * 4-bit texels follow the palette; their addresses go into the commands through DL_ADDR, where the N64 writes each
 * address minus 0x80000000 (its + 0x80000010 and + 0x80000030). The two texts come as their keys (MenuKey). */
void func_80108038_ovl2(Gfx **arg0, s32 arg1, MenuKey name, MenuKey secondName) {
    Gfx *g = *arg0;
    Part *p = D_801254AC[D_800BD5A0];
    s32 frame = arg1 & 0xFF;
    s32 alpha;
    s32 cx;
    s32 cy;
    s32 n;

    if (frame < 0x20) {
        alpha = frame * 8;
    } else if (frame >= 0x91) {
        alpha = 0;
    } else if (frame < 0x81) {
        alpha = 0xFF;
    } else {
        alpha = (0x90 - frame) << 4;
    }
    gDPWords(g++, 0xFC119623, 0xFF2FFFFF);
    gDPWords(g++, 0xFA000000, alpha | 0xFFFFFF00);
    cx = 0xF0;
    cy = 0xC8;
    while (p->id != 0) {
        MenuPicture *picture;

        gDPWords(g++, 0xDE000000, DL_ADDR(D_80125150));
        picture = func_800DF3BC_ovl1(p->id, 0);
        if (picture != NULL) {
            u16 *palette = (u16 *)(picture + 1); /* after the 16-byte header */
            u8 *texels = (u8 *)(palette + 16);   /* after the palette's 16 entries */
            s32 left = p->x * 480 / 320;
            s32 right = (p->x + p->width) * 480 / 320;
            s32 top = p->y;
            s32 bottom = top + p->height;
            s32 x0 = left;
            s32 x1 = right;
            s32 y0 = top;
            s32 y1 = bottom;
            s32 s0 = p->s0;
            s32 t0 = p->t0;
            s32 s1 = p->s1;
            s32 t1 = p->t1;

            gDPLoadTLUT(g++, 15, DL_ADDR(palette));
            gDPLoadTextureBlock_4b(g++, DL_ADDR(texels), 2, picture->width, picture->height, 0, 0, 0, 0, 0, 0, 0);
            func_800DB0D0_ovl1(&g, 0, cx + x0, cy + y0, cx + x1, cy + y1, s0, t0, s1, t1);
        }
        p++;
    }
    if (alpha != 0) {
        n = 0x30;
        if (D_800BD5A0 == 4) {
            n = 0x500;
        }
        func_80107D84_ovl2(&g, p->x, p->y, alpha, name, secondName, n, arg1 & 0xF00);
    }
    *arg0 = g;
}
#else
void func_80108038_ovl2(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
    Part *p = D_801254AC[D_800BD5A0];
    s32 frame = arg1 & 0xFF;
    s32 alpha;
    s32 cx;
    s32 cy;
    s32 n;

    if (frame < 0x20) {
        alpha = frame * 8;
    } else if (frame >= 0x91) {
        alpha = 0;
    } else if (frame < 0x81) {
        alpha = 0xFF;
    } else {
        alpha = (0x90 - frame) << 4;
    }
    gDPWords(g++, 0xFC119623, 0xFF2FFFFF);
    gDPWords(g++, 0xFA000000, alpha | 0xFFFFFF00);
    cx = 0xF0;
    cy = 0xC8;
    while (p->id != 0) {
        Tex *tex;

        gDPWords(g++, 0xDE000000, (u32)D_80125150);
        tex = func_800DF3BC_ovl1(p->id, 0);
        if (tex != NULL) {
            s32 left = p->x * 480 / 320;
            s32 right = (p->x + p->width) * 480 / 320;
            s32 top = p->y;
            s32 bottom = top + p->height;
            /* Copies, as an inline drawing helper would make of its arguments; without them the registers differ. */
            s32 x0 = left;
            s32 x1 = right;
            s32 y0 = top;
            s32 y1 = bottom;
            s32 s0 = p->s0;
            s32 t0 = p->t0;
            s32 s1 = p->s1;
            s32 t1 = p->t1;

            gDPLoadTLUT(g++, 15, (u8 *)tex + 0x80000010);
            gDPLoadTextureBlock_4b(g++, (u8 *)tex + 0x80000030, 2, tex->unk4, tex->unk6, 0, 0, 0, 0, 0, 0, 0);
            func_800DB0D0_ovl1(&g, 0, cx + x0, cy + y0, cx + x1, cy + y1, s0, t0, s1, t1);
        }
        p++;
    }
    if (alpha != 0) {
        n = 0x30;
        if (D_800BD5A0 == 4) {
            n = 0x500;
        }
        func_80107D84_ovl2(&g, p->x, p->y, alpha, arg2, arg3, n, arg1 & 0xF00);
    }
    *arg0 = g;
}
#endif
