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
#define VXY(x, y) (((u32)((y) << 18) >> 16) | (((u32)((x) << 18) >> 16) << 16))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))

typedef struct {
    u8 pad0[0x1290];
    s8 unk1290;
} S800A4480;

typedef struct {
    char unk0[0x16];
    char unk16[0x16];
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[8];
} Career;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000BBF0, func_800E0680_ovl1, func_801131CC_ovl3 (it returns a
                   * text's address) and func_800DCB14_ovl1 */
char *func_8000BBF0(u8);
s32 func_800E0680_ovl1(s32, s32 *, s32 *);
s32 func_801131CC_ovl3(s32);
void func_800DCB14_ovl1();
#endif
void func_80114294_ovl3(Gfx **, u16, s32, s32, s32, s32, u8);
#ifndef TARGET_PC /* on PC, port_decls.h declares the list D_800F3748 */
extern u8 D_F3748[];
#endif
extern u8 D_8014A2A0[];
extern u16 D_8014A694[];
extern u16 D_8014A69C[];
extern s32 D_8014A6A0[][4];
extern Career D_80158170[];
#ifdef TARGET_PC
/* PC: overlay 3 reads only +0x1290 of D_800A4480, which is D_800A5710, an s8 of its own (as func_801392F0_ovl3
 * names it). */
extern s8 D_800A5710;
#else
extern S800A4480 D_800A4480;
#endif

/* func_801196E8_ovl3 - name: drawCareerScreen(gfx)
 *
 * Draws three lines of a career's names (inferred): for each, a bar of D_F3748 from x - 10 to 480, the picture 0x4846
 * and the line's label picture (D_8014A694), and the name: D_80158170[0]'s first text (+0), its second (+0x16), or
 * the name of wrestler D_80158170[0].unk2C (func_8000BBF0). Then the picture 0x4847, two 16 by 16 pictures
 * (D_8014A69C at D_8014A6A0), and a row of 15 marks (picture 0x4858): the one at D_800A4480's +0x1290 with its name
 * (func_801131CC_ovl3), those before it small, those after it at half opacity beyond D_80158170[0].unk2D.
 *
 * Worth knowing:
 *   - func_8000BBF0 takes an int; this file declares its parameter a u8.
 *   - func_801131CC_ovl3 returns the address of a text; this file declares it as returning an s32.
 *   - "Career" is the file's own name for D_80158170's records; its meaning is inferred.
 */
void func_801196E8_ovl3(Gfx **arg0) {
    Gfx *g;
#ifdef TARGET_PC
    /* PC: the picture's texels and palette, as func_800E0680_ovl1 finds them, are pointers. */
    u8 *tex;
    u16 *pal;
#else
    s32 tex;
    s32 pal;
#endif
    s32 x = 0xA0;
    s32 y = 0x17;
    s32 i;
    s32 x2;
    s32 alpha;
    char *name;
    s32 *p;

    g = *arg0;
    GW(g++, 0xFB000000, 0xFF);
    GW(g++, 0xE200001C, 0x504240);
    for (i = 0; i < 3; i++) {
        GW(g++, 0xFC51FEA3, 0x44FE773B);
        GW(g++, 0xE200001C, 0x504240);
#ifdef TARGET_PC
        /* PC: the list's address through port.h's port_dl_write_addr; the N64 writes its physical address D_F3748. */
        port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call overlay 1's list D_800F3748 */
#else
        GW(g++, 0xDE000000, D_F3748);
#endif
        GW(g++, 0xFA000000, 0xFFFFFF80);
        GW(g++, 0x02100000, 0xFFFFFF80);
        GW(g++, 0x02100002, 0xFFFFFF80);
        GW(g++, 0x02100004, 0xFFFFFF80);
        GW(g++, 0x02100006, 0xFFFFFF80);
        GW(g++, 0x02180000, VXY(x - 10, y - 3));
        GW(g++, 0x02180002, VXY(480, y - 3));
        GW(g++, 0x02180004, VXY(x - 10, y));
        GW(g++, 0x02180006, VXY(480, y));
        GW(g++, 0x07000206, 0x604);
        gDPPipeSync(g++);
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        GW(g++, 0xFA000000, 0xFF);
        func_80114294_ovl3(&g, 0x4846, 0, y - 6, x, y + 6, 0xFF);
        func_80114294_ovl3(&g, D_8014A694[i], x - 0x50, y - 10, x - 15, y + 5, 0xFF);
        /* the do-while (0) is only there for the register choice (fp for name) */
        do {
            switch (i) {
            case 0:
                name = D_80158170[0].unk0;
                break;
            case 1:
                name = D_80158170[0].unk16;
                break;
            case 2:
#ifdef TARGET_PC
                /* PC: func_8000BBF0 returns the name's address as a u8 *; name keeps the same address. */
                name = (char *)func_8000BBF0(D_80158170[0].unk2C);
#else
                name = func_8000BBF0(D_80158170[0].unk2C);
#endif
                break;
            }
        } while (0);
        GW(g++, 0xFA000000, 0x6FFFFF);
#ifdef TARGET_PC
        /* PC: the name goes to func_800DCB14_ovl1 as a text's key (port_decls.h, MenuKey). */
        func_800DCB14_ovl1(&g, menu_key_text(name), 0x136, y - 3, 0xFF, 0x30, 0x118, 0xD);
#else
        func_800DCB14_ovl1(&g, name, 0x136, y - 3, 0xFF, 0x30, 0x118, 0xD);
#endif
        x += 0x2D;
        y += 0xF;
    }
    GW(g++, 0xFA000000, 0xFF);
    func_80114294_ovl3(&g, 0x4847, 0, 0x4E, 0x1E0, 0x5A, 0xFF);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    for (i = 0; i < 2; i++) {
        if (func_800E0680_ovl1(D_8014A69C[i], &tex, &pal) != 0) {
            gDPLoadTLUT(g++, 16, pal);
            gDPLoadTextureBlock_4b(g++, tex, 2, 16, 16, 0, 2, 2, 0, 0, 0, 0);
#ifdef TARGET_PC
            /* PC: the vertices' address through port.h's port_dl_write_addr. */
            port_dl_write_addr(g++, 0x01004008, D_8014A2A0); /* VTX: load the 4 vertices at D_8014A2A0 */
#else
            GW(g++, 0x01004008, D_8014A2A0);
#endif
            p = D_8014A6A0[i];
            GW(g++, 0x02180000, VXY(p[0], p[1]));
            GW(g++, 0x02180002, VXY(p[2], p[1]));
            GW(g++, 0x02180004, VXY(p[0], p[3]));
            GW(g++, 0x02180006, VXY(p[2], p[3]));
            GW(g++, 0x02140000, VST(0, 0));
            GW(g++, 0x02140002, VST(16, 0));
            GW(g++, 0x02140004, VST(0, 16));
            GW(g++, 0x02140006, VST(16, 16));
            GW(g++, 0x07000206, 0x604);
            gDPPipeSync(g++);
        }
    }
    y = 0x44;
    for (i = 0; i < 15; i++) {
        x2 = i * 22 + 90;
#ifdef TARGET_PC
        /* PC: +0x1290 of D_800A4480 is D_800A5710, as above. func_801131CC_ovl3 returns the address of an ordinal's
         * text ("1st", ...; never NULL), which func_800DCB14_ovl1 takes as a MenuKey. */
        if (i == D_800A5710) {
            func_80114294_ovl3(&g, 0x4858, x2 - 20, y - 8, x2 + 20, y + 8, 0xFF);
            u8 *ordinalText = func_801131CC_ovl3(D_800A5710);
            func_800DCB14_ovl1(&g, menu_key_text(ordinalText), x2, y, 0xFF, 0x30, 0x26, 0xC);
        } else if (i < D_800A5710) {
#else
        if (i == D_800A4480.unk1290) {
            func_80114294_ovl3(&g, 0x4858, x2 - 20, y - 8, x2 + 20, y + 8, 0xFF);
            func_800DCB14_ovl1(&g, func_801131CC_ovl3(D_800A4480.unk1290), x2, y, 0xFF, 0x30, 0x26, 0xC);
        } else if (i < D_800A4480.unk1290) {
#endif
            func_80114294_ovl3(&g, 0x4858, x2 - 15, y + 4, x2, y - 4, 0xFF);
        } else {
            alpha = 0x80;
            if (i < D_80158170[0].unk2D) {
                alpha = 0xFF;
            }
            func_80114294_ovl3(&g, 0x4858, x2, y + 4, x2 + 15, y - 4, alpha);
        }
    }
    *arg0 = g;
}
