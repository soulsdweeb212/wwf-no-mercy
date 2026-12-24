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
    char name[0x20];
    s32 x;
    s32 id;
    s32 *unk28;
    s32 *unk2C;
    s32 w;
} Tab;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0680_ovl1 */
s32 func_800E0680_ovl1(s32, s32 *, s32 *);
#endif
s32 func_801370A4_ovl3(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DCB14_ovl1 and the list D_800F3748 */
void func_800DCB14_ovl1();
extern u8 D_F3748[];
#endif
extern u8 D_8014A2A0[];
extern s32 D_8014A670[][4];
extern u16 D_8014A690[];
extern Tab D_80149924[];
extern Tab D_80149A28[];
extern Tab D_80149B60[];
extern Tab D_80149BFC[];
extern Tab D_80149D00[];

/* func_80118F78_ovl3 - name: drawTabs(gfx, selected, set)
 *
 * Draws two 16 by 16 pictures (D_8014A690, at the boxes D_8014A670) and then the tabs of a set: D_80149924 (5),
 * D_80149A28 (6), D_80149BFC (5), D_80149D00 (2) or D_80149B60 (3) for set 0 to 4. Each tab is drawn twice from
 * overlay 1's list D_F3748, first with its corners at +0x2C, then with those at +0x28: the first lit (0xA0 grey) and
 * the second dark (0x40) for a tab whose id is not `selected`, the other way round for the selected one; then its
 * name by func_800DCB14_ovl1 at the tab's x, with flag 0x2430 when selected, 0x2030 otherwise. The tab with id 12 is
 * dimmed when func_801370A4_ovl3 returns 0.
 *
 * Terms:
 *   tab   0x34 bytes: a name of 0x20 characters, x, id, the addresses of two lists of eight s32s (four corners),
 *         and the name's width.
 *
 * Worth knowing:
 *   - A set other than 0 to 4 leaves the table and the count unset: the code then reads whatever they held.
 *   - Each tab holds two addresses (its two lists of corners).
 */
void func_80118F78_ovl3(Gfx **arg0, s32 arg1, s32 arg2) {
#ifdef TARGET_PC
    /* PC: the picture's texels and palette, as func_800E0680_ovl1 finds them, are pointers. */
    u8 *tex;
    u16 *pal;
#else
    s32 tex;
    s32 pal;
#endif
    Gfx *g = *arg0;
    s32 i;
    s32 j;
    s32 n;
    s32 on;
    Tab *tab;
    s32 *p;

    GW(g++, 0xE200001C, 0x504240);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xFA000000, 0xFF);
    for (i = 0; i < 2; i++) {
        if (func_800E0680_ovl1(D_8014A690[i], &tex, &pal) != 0) {
            gDPLoadTLUT(g++, 16, pal);
            gDPLoadTextureBlock_4b(g++, tex, 2, 16, 16, 0, 2, 2, 0, 0, 0, 0);
#ifdef TARGET_PC
            /* PC: the vertices' address through port.h's port_dl_write_addr. */
            port_dl_write_addr(g++, 0x01004008, D_8014A2A0); /* VTX: load the 4 vertices at D_8014A2A0 */
#else
            GW(g++, 0x01004008, D_8014A2A0);
#endif
            p = D_8014A670[i];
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
    switch (arg2) {
    case 0:
        tab = D_80149924;
        n = 5;
        break;
    case 1:
        tab = D_80149A28;
        n = 6;
        break;
    case 2:
        tab = D_80149BFC;
        n = 5;
        break;
    case 3:
        tab = D_80149D00;
        n = 2;
        break;
    case 4:
        tab = D_80149B60;
        n = 3;
        break;
    }
    for (i = 0; i < n; tab++, i++) {
        GW(g++, 0xFC51FEA3, 0x44FE773B);
        if (func_801370A4_ovl3() == 0 && tab->id == 12) {
            GW(g++, 0xFA000000, 0x60);
        } else {
            GW(g++, 0xFA000000, 0xFF);
        }
        for (j = 0; j < 2; j++) {
#ifdef TARGET_PC
            /* PC: the list's address through port.h's port_dl_write_addr; the N64 writes its physical address D_F3748. */
            port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call overlay 1's list D_800F3748 */
#else
            GW(g++, 0xDE000000, D_F3748);
#endif
            if (j == 0) {
                on = tab->id != arg1;
            } else {
                on = tab->id == arg1;
            }
            /* gSPModifyVertex (02100000: RGBA): the colours of vertices 0 to 3 */
            if (on) {
                GW(g++, 0x02100000, 0xA0A0A0FF);
                GW(g++, 0x02100002, 0xA0A0A0FF);
                GW(g++, 0x02100004, 0xA0A0A0FF);
                GW(g++, 0x02100006, 0xA0A0A0FF);
            } else {
                GW(g++, 0x02100000, 0x404040FF);
                GW(g++, 0x02100002, 0x404040FF);
                GW(g++, 0x02100004, 0x404040FF);
                GW(g++, 0x02100006, 0x404040FF);
            }
            if (j == 0) {
                p = tab->unk2C;
            } else {
                p = tab->unk28;
            }
            GW(g++, 0x02180000, VXY(tab->x + p[0], p[1] + 0x30));
            GW(g++, 0x02180002, VXY(tab->x + p[2], p[3] + 0x30));
            GW(g++, 0x02180004, VXY(tab->x + p[4], p[5] + 0x30));
            GW(g++, 0x02180006, VXY(tab->x + p[6], p[7] + 0x30));
            GW(g++, 0x07000206, 0x604);
        }
        gDPPipeSync(g++);
#ifdef TARGET_PC
        /* PC: the tab's name goes to func_800DCB14_ovl1 as a text's key (port_decls.h, MenuKey). */
        if (tab->id == arg1) {
            func_800DCB14_ovl1(&g, menu_key_text(tab->name), tab->x, 0x30, 0xFF, 0x2430, tab->w, 0xA);
        } else {
            func_800DCB14_ovl1(&g, menu_key_text(tab->name), tab->x, 0x30, 0xFF, 0x2030, tab->w, 0xA);
        }
#else
        if (tab->id == arg1) {
            func_800DCB14_ovl1(&g, tab->name, tab->x, 0x30, 0xFF, 0x2430, tab->w, 0xA);
        } else {
            func_800DCB14_ovl1(&g, tab->name, tab->x, 0x30, 0xFF, 0x2030, tab->w, 0xA);
        }
#endif
        gDPPipeSync(g++);
    }
    *arg0 = g;
}
