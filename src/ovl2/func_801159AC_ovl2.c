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
} Unk801159AC;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk801159AC, unkDC) == offsetof(ScenePicture, unkDC) &&
                   offsetof(Unk801159AC, unkE0) == offsetof(ScenePicture, unkE0) &&
                   offsetof(Unk801159AC, unkE2) == offsetof(ScenePicture, unkE2) &&
                   offsetof(Unk801159AC, unkE4) == offsetof(ScenePicture, unkE4) &&
                   offsetof(Unk801159AC, unkE6) == offsetof(ScenePicture, unkE6) &&
                   offsetof(Unk801159AC, unkEC) == offsetof(ScenePicture, unkEC) &&
                   offsetof(Unk801159AC, unkEE) == offsetof(ScenePicture, unkEE),
               "Unk801159AC is this file's view of ScenePicture");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))

#ifdef TARGET_PC
/* PC: what func_800E0E04_ovl1 gives for a text is port_decls.h's TextSlot: unkE is its height and unk10 its width. */
typedef TextSlot Img;
#else
typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    s16 unk10;
} Img;
#endif

void func_8000A3B8(Gfx **);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_800E0E04_ovl1, and the lists by their own addresses, D_800F3748 and D_800F3780.
 * D_8012ED3C, D_8012ED40 and D_8012ED44 are entries 7, 8 and 9 of the table of texts D_8012ED20 (port_decls.h), the
 * addresses of three texts; a variable of their own would be other memory. */
#define D_8012ED3C D_8012ED20[7]
#define D_8012ED40 D_8012ED20[8]
#define D_8012ED44 D_8012ED20[9]
#else
Img *func_800E0E04_ovl1(Gfx **, s32, u32);
extern s32 D_8012ED3C;
extern s32 D_8012ED40;
extern s32 D_8012ED44;
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

#ifdef TARGET_PC
/* PC: the text's width and height by their TextSlot names. */
#define QUADST() \
        GW(g++, 0x02140000, VST(0, 0)); \
        GW(g++, 0x02140002, VST(p->width, 0)); \
        GW(g++, 0x02140004, VST(0, p->height)); \
        GW(g++, 0x02140006, VST(p->width, p->height)); \
        GW(g++, 0x07000206, 0x604);
#else
#define QUADST() \
        GW(g++, 0x02140000, VST(0, 0)); \
        GW(g++, 0x02140002, VST(p->unk10, 0)); \
        GW(g++, 0x02140004, VST(0, p->unkE)); \
        GW(g++, 0x02140006, VST(p->unk10, p->unkE)); \
        GW(g++, 0x07000206, 0x604);
#endif

/* func_801159AC_ovl2 - name: drawZoomingTexts(gfx, picture)
 *
 * Draws three texts (entries 8, 7 and 9 of the table D_8012ED20) side by side around (+0xE0, +0xE2): the middle one
 * zooming in during the first 16 steps of +0xE6, the right one pulsing; all fade out from step 0x3C on.
 */
void func_801159AC_ovl2(Gfx **arg0, Unk801159AC *arg1) {
    s32 x[4];
    s32 y[4];
    Gfx *g = *arg0;
    Img *p;
    s32 a;
    s32 scale;
    s32 w;
    s32 w0;
    s32 h;
    s32 x0;

#ifdef TARGET_PC
    /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
#else
    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
#endif
    if (arg1->unkE6 < 0x3C) {
        a = 0xFF;
    } else if (arg1->unkE6 < 0x4B) {
        a = (0x4B - arg1->unkE6) * 15;
    } else {
        a = 0;
    }
    GW(g++, 0xFA000000, a & 0xFF);
    GW(g++, 0xFB000000, 0);
    func_8000A3B8(&g);
#ifdef TARGET_PC
    /* PC: overlay 1 is asked for the texts by their keys (menu_key_text, port_decls.h), where the N64 passes their
     * addresses; the text's fields are read by their TextSlot names. */
    p = func_800E0E04_ovl1(&g, menu_key_text(D_8012ED40), 0x80008000);
#else
    p = func_800E0E04_ovl1(&g, D_8012ED40, 0x80008000);
#endif
    if (p != NULL) {
        if (arg1->unkE6 < 0x10) {
            scale = arg1->unkE6 * 0x70 + 0x100;
        } else {
            scale = 0x800;
        }
#ifdef TARGET_PC
        /* PC: the fields by their names, as above. */
        w = p->width * scale / 256;
#else
        w = p->unk10 * scale / 256;
#endif
        x0 = arg1->unkE0 - w / 2;
        x[0] = x[2] = x0;
        x[1] = x[3] = x0 + w;
        w0 = w;
        if (arg1->unkE6 < 8) {
            scale = 0x100;
        } else if (arg1->unkE6 < 0x10) {
            scale = (arg1->unkE6 - 8) * 0xE0 + 0x100;
        } else {
            scale = 0x800;
        }
#ifdef TARGET_PC
        /* PC: the fields by their names, as above. */
        h = p->height * scale / 512;
#else
        h = p->unkE * scale / 512;
#endif
        y[0] = arg1->unkE2 - h;
        y[2] = arg1->unkE2 + h;
        y[1] = arg1->unkE2 - h;
        y[3] = arg1->unkE2 + h;
        GW(g++, 0x02180000, VXY(x[0], y[0]));
        GW(g++, 0x02180002, VXY(x[1], y[1]));
        GW(g++, 0x02180004, VXY(x[2], y[2]));
        GW(g++, 0x02180006, VXY(x[3], y[3]));
        QUADST();
    }
#ifdef TARGET_PC
    /* PC: the text by its key, as above. */
    p = func_800E0E04_ovl1(&g, menu_key_text(D_8012ED3C), 0x80008000);
#else
    p = func_800E0E04_ovl1(&g, D_8012ED3C, 0x80008000);
#endif
    if (p != NULL) {
#ifdef TARGET_PC
        /* PC: the fields by their names, as above. */
        x0 = arg1->unkE0 - w0 / 2 - p->width;
        GW(g++, 0x02180000, VXY(x0, arg1->unkE2 - p->height / 2));
        GW(g++, 0x02180002, VXY(x0 + p->width, arg1->unkE2 - p->height / 2));
        GW(g++, 0x02180004, VXY(x0, arg1->unkE2 + p->height / 2));
        GW(g++, 0x02180006, VXY(x0 + p->width, arg1->unkE2 + p->height / 2));
#else
        x0 = arg1->unkE0 - w0 / 2 - p->unk10;
        GW(g++, 0x02180000, VXY(x0, arg1->unkE2 - p->unkE / 2));
        GW(g++, 0x02180002, VXY(x0 + p->unk10, arg1->unkE2 - p->unkE / 2));
        GW(g++, 0x02180004, VXY(x0, arg1->unkE2 + p->unkE / 2));
        GW(g++, 0x02180006, VXY(x0 + p->unk10, arg1->unkE2 + p->unkE / 2));
#endif
        QUADST();
    }
#ifdef TARGET_PC
    /* PC: the text by its key, as above. */
    p = func_800E0E04_ovl1(&g, menu_key_text(D_8012ED44), 0x80008000);
#else
    p = func_800E0E04_ovl1(&g, D_8012ED44, 0x80008000);
#endif
    if (p != NULL) {
        x0 = arg1->unkE0 + w0 / 2;
        if (arg1->unkE6 < 0x10) {
            scale = arg1->unkE6 * 0x70 + 0x100;
        } else {
            scale = 0x800;
        }
#ifdef TARGET_PC
        /* PC: the fields by their names, as above. */
        w = p->width * scale / 256;
#else
        w = p->unk10 * scale / 256;
#endif
        if (arg1->unkE6 < 8) {
            a = 0;
        } else if (arg1->unkE6 < 0x10) {
            a = (arg1->unkE6 - 8) * 2;
        } else if (arg1->unkE6 >= 0x1E && arg1->unkE6 < 0x46) {
            if ((arg1->unkE6 - 0x1E) & 4) {
                a = ((arg1->unkE6 - 0x1E) & 3) * 4;
            } else {
                a = 0x10 - ((arg1->unkE6 - 0x1E) & 3) * 4;
            }
        } else {
            a = 0x10;
        }
        scale = a * 0x70 + 0x100;
#ifdef TARGET_PC
        /* PC: the fields by their names, as above. */
        h = p->height * scale / 512;
#else
        h = p->unkE * scale / 512;
#endif
        GW(g++, 0x02180000, VXY(x0, arg1->unkE2 - h));
        GW(g++, 0x02180002, VXY(x0 + w, arg1->unkE2 - h));
        GW(g++, 0x02180004, VXY(x0, arg1->unkE2 + h));
        GW(g++, 0x02180006, VXY(x0 + w, arg1->unkE2 + h));
        QUADST();
        x0 += w;
        if (arg1->unkE6 < 8) {
            a = 0;
        } else if (arg1->unkE6 < 0x10) {
            a = (arg1->unkE6 - 8) * 2;
        } else if (arg1->unkE6 >= 0x22 && arg1->unkE6 < 0x46) {
            if ((arg1->unkE6 - 0x22) & 4) {
                a = ((arg1->unkE6 - 0x22) & 3) * 4;
            } else {
                a = 0x10 - ((arg1->unkE6 - 0x22) & 3) * 4;
            }
        } else {
            a = 0x10;
        }
        scale = a * 0x70 + 0x100;
#ifdef TARGET_PC
        /* PC: the fields by their names, as above. */
        h = p->height * scale / 256;
#else
        h = p->unkE * scale / 256;
#endif
        GW(g++, 0x02180000, VXY(x0, arg1->unkE2 - h / 2));
        GW(g++, 0x02180002, VXY(x0 + w, arg1->unkE2 - h / 2));
        GW(g++, 0x02180004, VXY(x0, arg1->unkE2 + h / 2));
        GW(g++, 0x02180006, VXY(x0 + w, arg1->unkE2 + h / 2));
        QUADST();
    }
    *arg0 = g;
}
