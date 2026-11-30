#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Vtx;

typedef struct {
    u8 *image;
    u16 *palette;
} Font;

/* The drawing part of a 2D object (Obj + 8). */
typedef struct {
    u8 unk0[0xC];
    Vtx *unkC;
    Gfx *unk10;
    u8 *unk14;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    s8 unk1B;
} Part;

typedef struct {
    s32 row;
    s32 col;
} Pos;

typedef struct {
    s32 left, right;
} Margin;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define GW(pkt, a, b) \
    { \
        Gfx *_g = (Gfx *)(pkt); \
        _g->w0 = (u32)(a); \
        _g->w1 = (u32)(b); \
    }
#define gSPEndDisplayList(pkt) GW(pkt, 0xDF000000, 0)
#define gDPNoParam(pkt, c) GW(pkt, _SHIFTL(c, 24, 8), 0)
#define gDPPipeSync(pkt) gDPNoParam(pkt, 0xE7)
#define gDPLoadSync(pkt) gDPNoParam(pkt, 0xE6)
#define gDPTileSync(pkt) gDPNoParam(pkt, 0xE8)
#define gDPSetTextureImage(pkt, f, s, w, i) \
    GW(pkt, _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), i)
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
#define gSPVertex(pkt, v, n, v0) GW(pkt, _SHIFTL(0x01, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)
#define TRI(a, b, c) (_SHIFTL((a) * 2, 16, 8) | _SHIFTL((b) * 2, 8, 8) | _SHIFTL((c) * 2, 0, 8))
#define gSP2Triangles(pkt, a, b, c, d, e, f) GW(pkt, _SHIFTL(0x06, 24, 8) | TRI(a, b, c), TRI(d, e, f))
#define K0_TO_PHYS(x) ((u32)(x)-0x80000000)

s32 func_8003D7C0(u8 *);
void func_8000093C(void *);
void *func_800007D4(s32);
u32 func_80034AE0(void *);
Pos func_8014461C_ovl5(u8);
void func_801446C4_ovl5(Pos, Vtx *, s32, s32, s32, s32, u32);
void func_801447D8_ovl5(Pos, Vtx *, s32, s32, s32, s32, u32);
extern Margin D_8016D450[22][5];
extern u8 *D_8016D7E0[22];
extern u16 *D_8016D838;

/* A line of text in the 24 x 24 font; returns its width, or -1 if there is no text. arg4: proportional. */
s32 func_80143628_ovl5(Part *p, s32 width, s32 height, u8 *text, s32 arg4) {
    Pos pos[32];
    Vtx *vtx;
    Gfx *dl;
    s32 n, i, j, x, count, m;

    n = func_8003D7C0(text);
    if (n == 0) {
        return -1;
    }
    if (p->unk1B < n * 4) {
        if (p->unkC != NULL) {
            func_8000093C(p->unkC);
            p->unkC = NULL;
        }
        p->unk1B = n * 4;
        p->unkC = func_800007D4(p->unk1B * sizeof(Vtx));
    }
    for (i = 0; i < n; i++) {
        pos[i] = func_8014461C_ovl5(*text);
        text++;
    }
    dl = p->unk10;
    vtx = p->unkC;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFC40C281, 0xFF87FFFF);
    GW(dl++, 0xE200001C, 0x00504240);
    GW(dl++, 0xE3001001, 0x8000);
    gDPLoadTLUT(dl++, 16, K0_TO_PHYS(D_8016D838));
    GW(dl++, 0xE3000800, 0x800000);
    for (i = 0; i < 22; i++) {
        Vtx *start = vtx;

        count = 0;
        x = 0;
        if (arg4 != 0) {
            for (j = 0; j < n; j++) {
                x -= D_8016D450[pos[j].row][pos[j].col].left * width / 24;
                if (pos[j].row == i) {
                    func_801447D8_ovl5(pos[j], vtx, x, 0, width, height, -1);
                    count += 4;
                    vtx += 4;
                }
                x += width - D_8016D450[pos[j].row][pos[j].col].right * width / 24;
            }
        } else {
            for (j = 0; j < n; j++) {
                if (pos[j].row == i) {
                    /* the 16 x 16 font's function, as in the ROM */
                    func_801446C4_ovl5(pos[j], vtx, x, 0, width, height, -1);
                    count += 4;
                    vtx += 4;
                }
                x += width;
            }
        }
        if (count != 0) {
            gDPLoadTextureBlock_4b(dl++, K0_TO_PHYS(D_8016D7E0[i]), 2, 128, 24, 0, 2, 2, 0, 0, 0, 0);
            while (count > 0) {
                m = count > 32 ? 32 : count;
                gSPVertex(dl++, func_80034AE0(start), m, 0);
                for (j = 0; j < m; j += 4) {
                    gSP2Triangles(dl++, j, j + 2, j + 1, j, j + 3, j + 2);
                }
                count -= 32;
                start += 32;
            }
        }
    }
    gDPPipeSync(dl++);
    GW(dl++, 0xE3000800, 0);
    gSPEndDisplayList(dl++);
    return x;
}
