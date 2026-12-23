#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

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

#ifdef TARGET_PC
/* PC: the drawing part of a 2D object is its node, port.h's SceneNode. */
typedef SceneNode Part;
#else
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
#endif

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
#ifdef TARGET_PC
/* PC: the image's address goes into the command whole (port.h's port_dl_write_addr); the calls pass a pointer. */
#define gDPSetTextureImage(pkt, f, s, w, i) \
    port_dl_write_addr((Gfx *)(pkt), \
                       _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w)-1, 0, 12), i)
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
#ifdef TARGET_PC
/* PC: the vertices' address goes into the command whole (port_dl_write_addr); the calls pass a pointer. */
#define gSPVertex(pkt, v, n, v0) \
    port_dl_write_addr((Gfx *)(pkt), _SHIFTL(0x01, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)
#else
#define gSPVertex(pkt, v, n, v0) GW(pkt, _SHIFTL(0x01, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)
#endif
#define TRI(a, b, c) (_SHIFTL((a) * 2, 16, 8) | _SHIFTL((b) * 2, 8, 8) | _SHIFTL((c) * 2, 0, 8))
#define gSP2Triangles(pkt, a, b, c, d, e, f) GW(pkt, _SHIFTL(0x06, 24, 8) | TRI(a, b, c), TRI(d, e, f))
#define K0_TO_PHYS(x) ((u32)(x)-0x80000000)

s32 func_8003D7C0(u8 *);
void func_8000093C(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
void *func_800007D4(s32);
#endif
u32 func_80034AE0(void *);
void func_80143C00_ovl5(Vtx **, u8, s32, f32, u8);
s32 func_80144FE8_ovl5(u8 *);
extern Font D_8016D83C, D_8016D844, D_8016D84C, D_8016D854, D_8016D85C, D_8016D864;
extern Font D_8016D86C, D_8016D874, D_8016D87C, D_8016D884, D_8016D88C, D_8016D894;

/* A line of button pictures: each letter of the text stands for one. */
void func_80143EF0_ovl5(Part *p, s32 arg1, s32 arg2, u8 *text) {
    Vtx *vtx;
#ifdef TARGET_PC
    /* PC: the node's vertices, as an array (SceneNode keeps a void *). */
    Vtx *vertices;
#endif
    Gfx *dl;
    Font *font = NULL;
    s32 len, n, i, k;
    s32 w, h;
    f32 x;

    len = func_8003D7C0(text);
    n = func_80144FE8_ovl5(text);
    if (n == 0) {
        return;
    }
    if (n > 31) {
        n = 31;
    }
#ifdef TARGET_PC
    /* PC: the node's fields by name. */
    if (p->unk1B < n * 4) {
        if (p->vtx != NULL) {
            func_8000093C(p->vtx);
            p->vtx = NULL;
        }
        p->unk1B = n * 4;
        p->vtx = func_800007D4(p->unk1B * sizeof(Vtx));
    }
    dl = p->dl;
    vtx = p->vtx;
#else
    if (p->unk1B < n * 4) {
        if (p->unkC != NULL) {
            func_8000093C(p->unkC);
            p->unkC = NULL;
        }
        p->unk1B = n * 4;
        p->unkC = func_800007D4(p->unk1B * sizeof(Vtx));
    }
    dl = p->unk10;
    vtx = p->unkC;
#endif
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFC40C281, 0xFF87FFFF);
    GW(dl++, 0xE200001C, 0x00504240);
    GW(dl++, 0xE3001001, 0x8000);
    GW(dl++, 0xE3000800, 0x800000);
    x = -(f32)(len - 1) * 5.0f;
    k = 0;
    for (i = 0; i < len; i++) {
        w = 16;
        h = 16;
        switch (*text) {
            case '(':
                func_80143C00_ovl5(&vtx, 0, i, x, 0);
                font = &D_8016D86C;
                break;
            case ')':
                func_80143C00_ovl5(&vtx, 2, i, x, 0);
                font = &D_8016D86C;
                break;
            case 'A':
                func_80143C00_ovl5(&vtx, 0, i, x, 0);
                font = &D_8016D83C;
                break;
            case 'B':
                func_80143C00_ovl5(&vtx, 0, i, x, 0);
                font = &D_8016D844;
                break;
            case 'C':
                func_80143C00_ovl5(&vtx, 2, i, x, 0);
                font = &D_8016D84C;
                break;
            case '3':
                func_80143C00_ovl5(&vtx, 0, i, x, 0);
                font = &D_8016D854;
                break;
            case 'P':
                func_80143C00_ovl5(&vtx, 0, i, x, 0);
                font = &D_8016D85C;
                break;
            case 'U':
                func_80143C00_ovl5(&vtx, 0, i, x, 0);
                font = &D_8016D864;
                break;
            case 'D':
                func_80143C00_ovl5(&vtx, 2, i, x, 0);
                font = &D_8016D864;
                break;
            case 'L':
                func_80143C00_ovl5(&vtx, 3, i, x, 0);
                font = &D_8016D864;
                break;
            case 'R':
                func_80143C00_ovl5(&vtx, 1, i, x, 0);
                font = &D_8016D864;
                break;
            case '8':
                func_80143C00_ovl5(&vtx, 0, i, x, 0);
                font = &D_8016D87C;
                break;
            case '2':
                func_80143C00_ovl5(&vtx, 2, i, x, 0);
                font = &D_8016D87C;
                break;
            case '4':
                func_80143C00_ovl5(&vtx, 3, i, x, 0);
                font = &D_8016D87C;
                break;
            case '6':
                func_80143C00_ovl5(&vtx, 1, i, x, 0);
                font = &D_8016D87C;
                break;
            case '+':
                func_80143C00_ovl5(&vtx, 0, i, x, 0);
                font = &D_8016D874;
                break;
            case 'F':
                func_80143C00_ovl5(&vtx, 0, i, x, 1);
                font = &D_8016D884;
                w = 48;
                h = 32;
                break;
            case 'T':
                func_80143C00_ovl5(&vtx, 0, i, x, 2);
                font = &D_8016D88C;
                w = 32;
                h = 16;
                break;
            case 'H':
                func_80143C00_ovl5(&vtx, 0, i, x, 2);
                font = &D_8016D894;
                w = 32;
                h = 16;
                break;
            case ' ':
                text++;
                continue;
        }
#ifdef TARGET_PC
        /* PC: the addresses go into the commands whole (gDPSetTextureImage and gSPVertex above). */
        vertices = p->vtx;
        gDPLoadTLUT(dl++, 16, font->palette);
        gDPLoadTextureBlock_4b(dl++, font->image + 8, 2, w, h, 0, 2, 2, 0, 0, 0, 0);
        gSPVertex(dl++, &vertices[k * 4], 4, 0);
#else
        gDPLoadTLUT(dl++, 16, K0_TO_PHYS(font->palette));
        gDPLoadTextureBlock_4b(dl++, K0_TO_PHYS(font->image + 8), 2, w, h, 0, 2, 2, 0, 0, 0, 0);
        gSPVertex(dl++, func_80034AE0(&p->unkC[k * 4]), 4, 0);
#endif
        gSP2Triangles(dl++, 0, 2, 1, 1, 2, 3);
        text++;
        k++;
    }
    gDPPipeSync(dl++);
    GW(dl++, 0xE3000800, 0);
    gSPEndDisplayList(dl++);
}
