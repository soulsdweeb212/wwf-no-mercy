#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: the record is port_decls.h's ScenePicture, whose node (port.h's SceneNode) is longer on the PC, so its fields
 * move; the fields this file reads have the same names there, and +0xE4 is only tested against 0. */
typedef ScenePictureInfo Anim;
typedef ScenePicture Unk80116394;
#else
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} Anim;

typedef struct {
    u8 pad0[0xDC];
    Anim *unkDC;
    s16 unkE0;
    s16 unkE2;
    u16 unkE4;
    s16 unkE6;
    u8 padE8[4];
    s16 unkEC;
    s16 unkEE;
} Unk80116394;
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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80110820_ovl2 */
u8 *func_80110820_ovl2(s32);
#endif
void func_801111C0_ovl2(Gfx **, Unk80116394 *);
void func_80111960_ovl2(Gfx **, Unk80116394 *);
void func_80111CCC_ovl2(Gfx **, Unk80116394 *);
void func_8011209C_ovl2(Gfx **, Unk80116394 *);
void func_80112454_ovl2(Gfx **, Unk80116394 *);
void func_801125E8_ovl2(Gfx **, Unk80116394 *);
void func_80112B40_ovl2(Gfx **, Unk80116394 *);
void func_80112FBC_ovl2(Gfx **, Unk80116394 *);
void func_801132F4_ovl2(Gfx **, Unk80116394 *);
void func_80113A90_ovl2(Gfx **, Unk80116394 *);
void func_80113DE0_ovl2(Gfx **, Unk80116394 *);
void func_80114674_ovl2(Gfx **, Unk80116394 *);
void func_80114AB8_ovl2(Gfx **, Unk80116394 *);
void func_801152E8_ovl2(Gfx **, Unk80116394 *);
void func_80115598_ovl2(Gfx **, Unk80116394 *);
void func_801159AC_ovl2(Gfx **, Unk80116394 *);
extern s32 D_800F2950;
#ifndef TARGET_PC /* on PC, port_decls.h declares the lists by their own addresses (D_800F3748, ...) */
extern u8 D_12E248[];
extern u8 D_12E360[];
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_80116394_ovl2 - name: drawPictureEffect(gfx, picture, front)
 *
 * Draws the effect that bits 0 to 4 of a scene picture's flags (its info record's +0x0A) name: in front of the picture
 * (front not 0) one of 17 effects (an animated full-screen picture of 20 frames, 0x2E frames of another, or one of the
 * drawing functions func_801111C0_ovl2 to func_801159AC_ovl2), behind it (front 0) func_80112FBC_ovl2,
 * func_80113A90_ovl2 or func_80115598_ovl2.
 *
 * Worth knowing:
 *   - Before drawing a frame of an animation it asks for the next frame's picture, so that it is cached in time.
 */
void func_80116394_ovl2(Gfx **arg0, Unk80116394 *arg1, s32 arg2) {
    Gfx *g = *arg0;
    s32 kind = arg1->unkDC->unkA & 0x1F;
    u8 *tex;
    s32 n;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;

    if (arg2 != 0) {
        switch (kind) {
        case 0x10:
        case 0x11:
            n = D_800F2950 % 20;
            tex = func_80110820_ovl2(n + 0xAB);
            if (tex != NULL) {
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
#ifdef TARGET_PC
                /* PC: the texels' address goes into the command (DL_ADDR), where the N64 writes their physical address. */
                gDPLoadTextureBlock_4b(g++, DL_ADDR(tex), 2, 64, 64, 0, 0, 0, 0, 0, 0, 0);
#else
                gDPLoadTextureBlock_4b(g++, tex - 0x80000000, 2, 64, 64, 0, 0, 0, 0, 0, 0, 0);
#endif
                if (kind == 0x10) {
                    x0 = 8;
                    y0 = 0x14;
                    x1 = 0x38;
                    y1 = 0x2A;
                } else {
                    x0 = 0x12;
                    y0 = 0xA;
                    x1 = 0x2E;
                    y1 = 0x2A;
                }
                GW(g++, 0x02180000, VXY(0, 0));
                GW(g++, 0x02180002, VXY(480, 0));
                GW(g++, 0x02180004, VXY(0, 240));
                GW(g++, 0x02180006, VXY(480, 240));
                GW(g++, 0x02140000, VST(x0, y0));
                GW(g++, 0x02140002, VST(x1, y0));
                GW(g++, 0x02140004, VST(x0, y1));
                GW(g++, 0x02140006, VST(x1, y1));
                GW(g++, 0x07000206, 0x604);
#ifdef TARGET_PC
                /* PC: the lists by their PC addresses, as above. */
                port_dl_write_addr(g++, 0xDE000000, D_8012E360); /* DL: call the list D_8012E360 */
#else
                GW(g++, 0xDE000000, D_12E360);
#endif
            }
            n++;
            n %= 20;
            func_80110820_ovl2(n + 0xAB);
            break;
        case 0x12:
            if (arg1->unkEC >= 0) {
                tex = func_80110820_ovl2(arg1->unkDC->unk0 + arg1->unkEC);
                if (tex != NULL) {
#ifdef TARGET_PC
                    /* PC: the lists by their PC addresses, as above. */
                    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
                    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
                    port_dl_write_addr(g++, 0xDE000000, D_8012E248); /* DL: call the list D_8012E248 */
#else
                    GW(g++, 0xDE000000, D_F3780);
                    GW(g++, 0xDE000000, D_F3748);
                    GW(g++, 0xDE000000, D_12E248);
#endif
#ifdef TARGET_PC
                    /* PC: the texels by their address, as above. */
                    gDPLoadTextureBlock_4b(g++, DL_ADDR(tex), 2, 64, 64, 0, 0, 0, 0, 0, 0, 0);
#else
                    gDPLoadTextureBlock_4b(g++, tex - 0x80000000, 2, 64, 64, 0, 0, 0, 0, 0, 0, 0);
#endif
                    GW(g++, 0x02180000, VXY(0, 0));
                    GW(g++, 0x02180002, VXY(480, 0));
                    GW(g++, 0x02180004, VXY(0, 240));
                    GW(g++, 0x02180006, VXY(480, 240));
                    GW(g++, 0x02140000, VST(0, 0));
                    GW(g++, 0x02140002, VST(64, 0));
                    GW(g++, 0x02140004, VST(0, 64));
                    GW(g++, 0x02140006, VST(64, 64));
                    GW(g++, 0x07000206, 0x604);
#ifdef TARGET_PC
                    /* PC: the lists by their PC addresses, as above. */
                    port_dl_write_addr(g++, 0xDE000000, D_8012E360); /* DL: call the list D_8012E360 */
#else
                    GW(g++, 0xDE000000, D_12E360);
#endif
                }
                if (arg1->unkEC < 0x2E) {
                    func_80110820_ovl2(arg1->unkDC->unk0 + arg1->unkEC + 1);
                }
            }
            break;
        case 3:
            func_8011209C_ovl2(&g, arg1);
            break;
        case 1:
            if (arg1->unkEC >= 0) {
                func_80111CCC_ovl2(&g, arg1);
            }
            break;
        case 4:
            if (arg1->unkEC >= 0) {
                func_80112454_ovl2(&g, arg1);
            }
            break;
        case 2:
            func_801125E8_ovl2(&g, arg1);
            break;
        case 5:
            if (arg1->unkE6 >= 0x1000 && (arg1->unkE6 & 0xFF) >= 0xA) {
                func_801111C0_ovl2(&g, arg1);
            } else if (arg1->unkE6 >= 0) {
                func_80111960_ovl2(&g, arg1);
            }
            break;
        case 6:
            func_80112B40_ovl2(&g, arg1);
            break;
        case 8:
            if (arg1->unkE4 != 0) {
                func_801132F4_ovl2(&g, arg1);
            }
            break;
        case 0xA:
            func_80113DE0_ovl2(&g, arg1);
            break;
        case 0xC:
            func_80114674_ovl2(&g, arg1);
            break;
        case 0xD:
            func_80114AB8_ovl2(&g, arg1);
            break;
        case 0xE:
            func_801152E8_ovl2(&g, arg1);
            break;
        case 0xF:
            func_801159AC_ovl2(&g, arg1);
            break;
        }
    } else {
        switch (kind) {
        case 7:
            func_80112FBC_ovl2(&g, arg1);
            break;
        case 9:
            func_80113A90_ovl2(&g, arg1);
            break;
        case 0xB:
            func_80115598_ovl2(&g, arg1);
            break;
        }
    }
    *arg0 = g;
}
