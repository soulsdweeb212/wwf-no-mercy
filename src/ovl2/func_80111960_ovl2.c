#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: what func_800DF3BC_ovl1 gives for a text is port_decls.h's TextSlot: unk4 is its image, unkC its pitch, unkE its
 * height and unk10 its width. */
typedef TextSlot Img;
#else
typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Img;
#endif

typedef struct {
#ifdef TARGET_PC
    /* PC: the record is port_decls.h's ScenePicture, whose node is longer on the PC: the fields below lie further on. */
    u8 pad0[SCENE_PICTURE_PC_OFFSET(0xE6)];
#else
    u8 pad0[0xE6];
#endif
    s16 unkE6;
} Unk80111960;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk80111960, unkE6) == offsetof(ScenePicture, unkE6),
               "Unk80111960 is this file's view of ScenePicture");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define gDPFillRectangle(pkt, ulx, uly, lrx, lry) { \
    Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = (_SHIFTL(0xF6, 24, 8) | _SHIFTL(lrx, 14, 10) | _SHIFTL(lry, 2, 10)); \
    _g->w1 = (_SHIFTL(ulx, 14, 10) | _SHIFTL(uly, 2, 10)); }

void func_8000A3B8(Gfx **);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A888, func_8000AE38, func_800DACD8_ovl1 and func_800DF3BC_ovl1 */
s32 func_8000A888(s32, s32);
s32 func_8000AE38(s32);
void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
Img *func_800DF3BC_ovl1(s32, s32);
#endif
void func_801113B4_ovl2(Gfx **, s32, s32);
void func_80111650_ovl2(Gfx **, Unk80111960 *);

/* func_80111960_ovl2 - name: drawScanlinesAndNames(gfx, picture)
 *
 * Draws every other line of the screen as it is uncovered (+0xE6 * 30 lines), the crosshair (func_80111650_ovl2),
 * a frame around the screen, then eight wrestlers' names scrolling in from the right (func_8000A888 gives the name of
 * wrestler n, overlay 1 draws it), and the flash picture (func_801113B4_ovl2).
 *
 * Worth knowing:
 *   - The names are texts that func_8000A888 returns by address; overlay 1 takes each address as the text's key.
 */
void func_80111960_ovl2(Gfx **arg0, Unk80111960 *arg1) {
    Gfx *g = *arg0;
    Img *p;
    s32 r;
    s32 w;
    s32 i;

    GW(g++, 0xE200001C, 0);
    GW(g++, 0xE3000A01, 0x300000);
    GW(g++, 0xF7000000, 0x00010001);
    for (i = arg1->unkE6 & 1; i < 0xF0; i += 2) {
        if (arg1->unkE6 * 30 < i) {
            break;
        }
        gDPFillRectangle(g++, 0, i, 0x1E0, i);
    }
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xF7000000, 0x07C107C1);
    func_80111650_ovl2(&g, arg1);
    if (arg1->unkE6 < 8) {
        r = arg1->unkE6 * 4;
    } else {
        r = 0x20;
    }
    w = r * 0x1E0 / 320;
    gDPFillRectangle(g++, w, r, 0x1E0 - w, r);
    gDPFillRectangle(g++, w, 0xF0 - r, 0x1E0 - w, 0xF0 - r);
    gDPFillRectangle(g++, w, r, w, 0xF0 - r);
    gDPFillRectangle(g++, 0x1E0 - w, r, 0x1E0 - w, 0xF0 - r);
    GW(g++, 0xE7000000, 0);
    func_8000A3B8(&g);
    GW(g++, 0xE3000C00, 0);
    GW(g++, 0xFA000000, 0x80);
    GW(g++, 0xE3000A01, 0);
    GW(g++, 0xE200001C, 0x5041C8);
    if (arg1->unkE6 < 8) {
        r = 0x240 - arg1->unkE6 * 16;
    } else {
        r = 0x1C0;
    }
    for (i = 0; i < 8; i++) {
#ifdef TARGET_PC
        /* PC: func_8000A888 gives the text's address, which overlay 1 is asked for by its key (menu_key_text,
         * port_decls.h); the N64 passes the address itself. The text's fields are read by their TextSlot names. */
        u8 *text = func_8000A888(func_8000AE38((arg1->unkE6 + i) % 64 + 1), 0);
        p = func_800DF3BC_ovl1(menu_key_text(text), 0);
        if (p != NULL) {
            func_800DACD8_ovl1(&g, p->image, 0, r - p->width, i * 0x14 + 0x28, p->pitch, p->height, p->pitch, p->height);
        }
#else
        p = func_800DF3BC_ovl1(func_8000A888(func_8000AE38((arg1->unkE6 + i) % 64 + 1), 0), 0);
        if (p != NULL) {
            func_800DACD8_ovl1(&g, p->unk4, 0, r - p->unk10, i * 0x14 + 0x28, p->unkC, p->unkE, p->unkC, p->unkE);
        }
#endif
    }
    if (arg1->unkE6 < 8) {
        r = arg1->unkE6 * 8;
    } else {
        r = 0x40;
    }
    func_801113B4_ovl2(&g, arg1->unkE6, r);
    *arg0 = g;
}
