#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: the picture's ScenePictureInfo and its node's work block (port.h's WorkBlock), whose unk24 is the depth that
 * this function sets. */
typedef ScenePictureInfo Anim;
typedef WorkBlock Sub;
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
    u8 pad0[0x24];
    f32 unk24;
} Sub;
#endif

#ifdef TARGET_PC
/* PC: what func_800DF3BC_ovl1 gives for a text is port_decls.h's TextSlot: unk4 is its image, unkC its pitch and unkE
 * its height. */
typedef TextSlot Img;
#else
typedef struct {
    s32 unk0;
    u8 *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
} Img;
#endif

#ifdef TARGET_PC
/* PC: the record is port_decls.h's ScenePicture, whose node (port.h's SceneNode) is longer on the PC, so every field
 * moves. This view keeps the file's names at the PC's places, which the asserts below check against ScenePicture's;
 * +0xE4, +0xEA and +0xEC stay u16, as this function reads them (lhu). */
typedef struct {
    u8 pad0[0x20];
    Gfx *unk10;      /* N64 +0x10: the node's display list */
    Sub *unk14;      /* +0x14: the node's first work block */
    u8 unk18;        /* +0x18 */
    u8 pad19[3];
    f32 unk1C[4][4]; /* +0x1C: the node's matrix against its parent */
    u8 pad5C[0x84];  /* +0x5C: the node's other two matrices, and on the PC its padding */
    Anim *unkDC;     /* +0xDC */
    s16 unkE0;       /* +0xE0 */
    s16 unkE2;       /* +0xE2 */
    u16 unkE4;       /* +0xE4 */
    s16 unkE6;       /* +0xE6 */
    u8 unkE8;        /* +0xE8 */
    u8 unkE9;        /* +0xE9 */
    u16 unkEA;       /* +0xEA */
    u16 unkEC;       /* +0xEC */
    s16 unkEE;       /* +0xEE */
} Node;
_Static_assert(sizeof(Node) == sizeof(ScenePicture), "Node is this file's view of ScenePicture");
_Static_assert(offsetof(Node, unk10) == offsetof(ScenePicture, node.dl) &&
                   offsetof(Node, unk14) == offsetof(ScenePicture, node.work) &&
                   offsetof(Node, unk18) == offsetof(ScenePicture, node.unk18) &&
                   offsetof(Node, unk1C) == offsetof(ScenePicture, node.local),
               "Node's node fields lie where SceneNode has them");
_Static_assert(offsetof(Node, unkDC) == offsetof(ScenePicture, unkDC) &&
                   offsetof(Node, unkE4) == offsetof(ScenePicture, unkE4) &&
                   offsetof(Node, unkE8) == offsetof(ScenePicture, unkE8) &&
                   offsetof(Node, unkEE) == offsetof(ScenePicture, unkEE),
               "Node's own fields lie where ScenePicture has them");
#else
typedef struct {
    u8 pad0[0x10];
    Gfx *unk10;
    Sub *unk14;
    u8 unk18;
    u8 pad19[3];
    f32 unk1C[4][4];
    u8 pad5C[0x80];
    Anim *unkDC;
    s16 unkE0;
    s16 unkE2;
    u16 unkE4;
    s16 unkE6;
    u8 unkE8;
    u8 unkE9;
    u16 unkEA;
    u16 unkEC;
    s16 unkEE;
} Node;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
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

void func_8000A3B8(Gfx **);
void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DACD8_ovl1 and func_800DB2A4_ovl1 */
void func_800DACD8_ovl1(Gfx **, u8 *, s32, s32, s32, s32, s32, s32, s32);
void func_800DB2A4_ovl1(Gfx **, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_800DB9E8_ovl1(Gfx **, u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
Img *func_800DF3BC_ovl1(s32, s32);
#endif
void func_800E20C4_ovl1(f32 (*)[4]);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801108A8_ovl2 */
s32 func_801108A8_ovl2(s32, u8 **, u8 **);
#endif
void func_80116394_ovl2(Gfx **, Node *, s32);
void func_80116ADC_ovl2(Gfx **, Node *);
#ifndef TARGET_PC /* on PC, port_decls.h declares these (lists, a palette, texts) by their own addresses */
extern u8 D_12E2A8[];
extern u8 D_12E360[];
extern u8 D_12ECAC[];
extern u8 D_131398[];
extern s32 D_8012ED20[];
extern u8 D_800F3DA0[];
extern u8 D_F36C8[];
extern u8 D_F3748[];
extern u8 D_F3780[];
extern u8 D_F37B0[];
#endif

/* func_80116F40_ovl2 - name: buildPictureList(gfx, picture)
 *
 * Builds the display list of one scene picture and points its node at it (+0x10): when the picture is not shown
 * (+0xE8 has neither 0x10 nor 0x20), a list that only ends. Otherwise it sets the node's depth order (+0xE9), then
 * draws the effect in front (func_80116394_ovl2), the picture itself (a text of D_8012ED20 when its flags have 0x1000,
 * else a picture resource) at its place, scale, angle and alpha, the effect behind and the transition
 * (func_80116ADC_ovl2).
 *
 * Worth knowing:
 *   - A picture drawn at its own size uses func_800DACD8_ovl1, one with an angle func_800DB2A4_ovl1, others
 *     func_800DB9E8_ovl1.
 *   - Flag 0x80 of +0xE8 loads the palette D_12ECAC instead (the address 0x8012ECAC written as a physical one).
 */
void func_80116F40_ovl2(Gfx **arg0, Node *arg1) {
    Gfx *g = *arg0;
    u8 *img;
#ifdef TARGET_PC
    /* PC: func_801108A8_ovl2 gives the palette as 16-bit entries (port_decls.h). */
    u16 *pal;
#else
    u8 *pal;
#endif
    Img *p;
    s32 flags = 0;
    s32 a;
    s32 w;
    s32 h;
    s32 sw;
    s32 sh;
    s32 siz;

    arg1->unk10 = g;
    if (!(arg1->unkE8 & 0x30)) {
        arg1->unk18 |= 0x80;
        GW(g++, 0xDF000000, 0);
        return;
    }
    if (arg1->unkDC->unkA & 0x80) {
        func_80035D50(arg1->unk1C, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    } else {
        func_800E20C4_ovl1(arg1->unk1C);
    }
    if (arg1->unkE8 & 0x10) {
        arg1->unk18 = 0;
        arg1->unk14->unk24 = arg1->unkE9 * -100 + 30000;
    } else {
        arg1->unk18 = 5;
        arg1->unk14->unk24 = arg1->unkE9 * -100 - 30000;
    }
#ifdef TARGET_PC
    /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
    port_dl_write_addr(g++, 0xDE000000, D_800F36C8); /* DL: call the list D_800F36C8 */
#else
    GW(g++, 0xDE000000, D_F36C8);
#endif
    GW(g++, 0xE2001E01, 0);
    GW(g++, 0xE200001C, 0x5041C8);
    GW(g++, 0xE3001201, 0x2000);
    if (arg1->unkDC->unkA & 0x1F) {
        func_80116394_ovl2(&g, arg1, 1);
    }
    a = (arg1->unkEA < 0x100) ? arg1->unkEA : 0xFF;
    if (arg1->unkDC->unkA & 0x1000) {
#ifdef TARGET_PC
        /* PC: overlay 1 is asked for the text by its key (menu_key_text, port_decls.h), where the N64 passes its
         * address; the text's image by its TextSlot name. */
        p = func_800DF3BC_ovl1(menu_key_text(D_8012ED20[arg1->unkDC->unk0]), 0x8000);
        if (p == NULL) {
            a = 0;
        } else {
            img = p->image;
        }
#else
        p = func_800DF3BC_ovl1(D_8012ED20[arg1->unkDC->unk0], 0x8000);
        if (p == NULL) {
            a = 0;
        } else {
            img = p->unk4;
        }
#endif
    } else if (func_801108A8_ovl2(arg1->unkDC->unk0, &img, &pal) == 0) {
        a = 0;
    }
    if (!(arg1->unkDC->unkA & 0x8000) && a != 0) {
        if (arg1->unkDC->unkA & 0x1000) {
#ifdef TARGET_PC
            /* PC: the text's pitch and height by their TextSlot names. */
            w = p->pitch * arg1->unkE4 / 256;
            h = p->height * arg1->unkE4 / 256;
            sw = p->pitch;
            sh = p->height;
#else
            w = p->unkC * arg1->unkE4 / 256;
            h = p->unkE * arg1->unkE4 / 256;
            sw = p->unkC;
            sh = p->unkE;
#endif
        } else {
            w = arg1->unkDC->unk6 * arg1->unkE4 / 256;
            h = arg1->unkDC->unk8 * arg1->unkE4 / 256;
            sw = arg1->unkDC->unk2;
            sh = arg1->unkDC->unk4;
        }
        if (arg1->unkDC->unkA & 0x800) {
            flags |= 0x800;
        } else if (arg1->unkDC->unkA & 0x400) {
            if (arg1->unkEE != 0) {
                flags |= 0x400;
            } else {
                s32 t;

                if (arg1->unkDC->unkA & 0x1000) {
#ifdef TARGET_PC
                    /* PC: the text's pitch by its TextSlot name, as above. */
                    w = p->pitch * arg1->unkE4 / 256 * 480 / 320;
#else
                    w = p->unkC * arg1->unkE4 / 256 * 480 / 320;
#endif
                } else {
                    w = arg1->unkDC->unk6 * arg1->unkE4 / 256 * 480 / 320;
                }

            }
        } else if (w == arg1->unkDC->unk2 && h == arg1->unkDC->unk4) {
            flags |= 0x800;
        }
        if (flags & 0x800) {
#ifdef TARGET_PC
            /* PC: the lists by their PC addresses, as above. */
            port_dl_write_addr(g++, 0xDE000000, D_800F37B0); /* DL: call the list D_800F37B0 */
#else
            GW(g++, 0xDE000000, D_F37B0);
#endif
        } else {
#ifdef TARGET_PC
            /* PC: the lists by their PC addresses, as above. */
            port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
            port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
#else
            GW(g++, 0xDE000000, D_F3780);
            GW(g++, 0xDE000000, D_F3748);
#endif
        }
        if (arg1->unkDC->unkA & 0x2000) {
#ifdef TARGET_PC
            /* PC: the lists by their PC addresses, as above. */
            port_dl_write_addr(g++, 0xDE000000, D_80131398); /* DL: call the list D_80131398 */
            port_dl_write_addr(g++, 0xDE000000, D_8012E2A8); /* DL: call the list D_8012E2A8 */
#else
            GW(g++, 0xDE000000, D_131398);
            GW(g++, 0xDE000000, D_12E2A8);
#endif
            if (arg1->unkDC->unkA & 0x4000) {
                GW(g++, 0xFB000000, 0xFF0000FF);
                GW(g++, 0xFA000000, 0xFF000000 | (a & 0xFF));
            } else {
                GW(g++, 0xFB000000, 0xFFFFFFFF);
                GW(g++, 0xFA000000, 0xFFFFFF00 | (a & 0xFF));
            }
            siz = 0;
        } else {
            GW(g++, 0xFB000000, 0);
            GW(g++, 0xFA000000, a & 0xFF);
#ifdef TARGET_PC
            /* PC: the palettes' addresses go into the commands (DL_ADDR), where the N64 writes their physical addresses
             * (D_12ECAC is that of the palette D_8012ECAC). */
            if (arg1->unkDC->unkA & 0x1000) {
                func_8000A3B8(&g);
                siz = 0;
            } else if (arg1->unkE8 & 0x80) {
                gDPLoadTLUT(g++, 15, DL_ADDR(D_8012ECAC));
                siz = 0;
            } else if (arg1->unkDC->unkA & 0x4000) {
                gDPLoadTLUT(g++, 255, DL_ADDR(pal));
                siz = 1;
            } else {
                gDPLoadTLUT(g++, 15, DL_ADDR(pal));
                siz = 0;
            }
#else
            if (arg1->unkDC->unkA & 0x1000) {
                func_8000A3B8(&g);
                siz = 0;
            } else if (arg1->unkE8 & 0x80) {
                gDPLoadTLUT(g++, 15, D_12ECAC);
                siz = 0;
            } else if (arg1->unkDC->unkA & 0x4000) {
                gDPLoadTLUT(g++, 255, pal - 0x80000000);
                siz = 1;
            } else {
                gDPLoadTLUT(g++, 15, pal - 0x80000000);
                siz = 0;
            }
#endif
        }
        if (flags & 0x800) {
            func_800DACD8_ovl1(&g, img, siz, arg1->unkE0 - w / 2, arg1->unkE2 - h / 2, sw, sh, sw, sh);
        } else if (flags & 0x400) {
            func_800DB2A4_ovl1(&g, img, siz, arg1->unkE0, arg1->unkE2, sw - 1, sh - 1, w, h, sw, arg1->unkEE);
        } else {
            func_800DB9E8_ovl1(&g, img, siz, arg1->unkE0 - w / 2, arg1->unkE2 - h / 2, sw - 1, sh - 1, w, h, sw);
        }
        if (arg1->unkDC->unkA & 0x2000) {
#ifdef TARGET_PC
            /* PC: the lists by their PC addresses, as above. */
            port_dl_write_addr(g++, 0xDE000000, D_8012E360); /* DL: call the list D_8012E360 */
#else
            GW(g++, 0xDE000000, D_12E360);
#endif
        }
    }
    if (arg1->unkDC->unkA & 0x1F) {
        func_80116394_ovl2(&g, arg1, 0);
    }
    if (arg1->unkDC->unkA & 0x300) {
        func_80116ADC_ovl2(&g, arg1);
    }
#ifdef TARGET_PC
    /* PC: the list by its PC address, as above. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3DA0); /* DL: call the list D_800F3DA0 */
#else
    GW(g++, 0xDE000000, D_800F3DA0);
#endif
    GW(g++, 0xDF000000, 0);
    *arg0 = g;
}
