#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: Tex is the header of a picture, port_decls.h's MenuPicture (unk4 is its width, unk6 its height). */
typedef MenuPicture Tex;
#else
typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
#endif

typedef struct {
    s16 x;
    u8 y;
    s8 unk3;
    u8 unk4;
} Pos;

typedef struct {
    u16 unk0;
    u16 unk2;
#ifdef TARGET_PC
    /* PC: +4 holds the address of the picture's key frames (func_800F04B8_ovl1 reads it as its Track's unk4), 8 bytes
     * on the PC (tools/port_tables.py, D_80103148). */
    void *unk4;
#else
    u8 pad4[4];
#endif
} Elem;

typedef struct {
    s16 unk0;
    s16 unk2;
} State;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DB2A4_ovl1 and func_800E0680_ovl1 */
void func_800DB2A4_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);
#endif
void func_800F04B8_ovl1(Pos *, Elem *, State *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800F068C_ovl1 */
Tex *func_800F068C_ovl1(s32, s32 *, s32 *);
#endif
extern Elem *D_80103148[];
extern s16 D_80104C30;
extern State D_80104C38[];
extern s16 D_80106158;
extern s16 D_80106674;
#ifndef TARGET_PC /* on PC, port_decls.h declares the display list D_800F3780 (overlay 1's data) */
extern u8 D_F3780[];
#endif

/* func_800F0748_ovl1 - name: drawScreenPictures(gfx)
 *
 * Draws the pictures of screen D_80106674 (the list D_80103148[screen], ended by key 0): each at the place
 * func_800F04B8_ovl1 works out, faded and scaled by it, a picture or a frame of the animation (bits 0x300), through
 * func_800DB2A4_ovl1. Restarts the animations when the screen changes.
 */
void func_800F0748_ovl1(Gfx **arg0) {
    Pos pos;
#ifdef TARGET_PC
    /* PC: the addresses of the picture's texels and palette are pointers (s32s on the N64). */
    u8 *img;
    u16 *pal;
#else
    s32 img;
    s32 pal;
#endif
    Gfx *g = *arg0;
    Elem *e;
    State *st;
    Tex *p;
    s32 i;
    s32 n;
    s32 w;
    s32 k;

    if (D_80106674 != D_80104C30 || D_80106158 == 0) {
        D_80104C30 = D_80106674;
        D_80106158 = 0;
        for (i = 0; i < 4; i++) {
            D_80104C38[i].unk0 = D_80104C38[i].unk2 = 0;
        }
    }
    e = D_80103148[D_80106674];
    GW(g++, 0xFA000000, 0xFF);
    GW(g++, 0xFB000000, 0);
    GW(g++, 0xE3000C00, 0x80000);
    st = D_80104C38;
    while (e->unk0 != 0) {
        func_800F04B8_ovl1(&pos, e, st);
        if (e->unk2 & 0x300) {
            if (e->unk2 & 0x100) {
                n = D_80106158;
            } else {
                u16 m = e->unk2 & 0xFF;
                if (m < D_80106158) {
                    n = 0;
                } else {
                    s32 d = m - 0x3C;

                    n = D_80106158 - d;
                }
            }
            p = func_800F068C_ovl1(n, &img, &pal);
        } else {
            p = func_800E0680_ovl1(e->unk0, &img, &pal);
        }
        if (p != NULL && pos.unk4 < 0xFF) {
#ifdef TARGET_PC
            /* PC: the addresses of the display list and of the palette go through DL_ADDR (the N64 writes the
             * palette's physical address). */
            port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
            port_dl_write_addr(g++, 0xFD100000, pal); /* SETTIMG: the palette, RGBA 16-bit */
#else
            GW(g++, 0xDE000000, D_F3780);
            GW(g++, 0xFD100000, pal - 0x80000000);
#endif
            GW(g++, 0xE8000000, 0);
            GW(g++, 0xF5000100, 0x07000000);
            GW(g++, 0xE6000000, 0);
            GW(g++, 0xF0000000, 0x0703C000);
            GW(g++, 0xE7000000, 0);
#ifdef TARGET_PC
            /* PC: MenuPicture names the width. */
            w = p->width * (0x100 - pos.unk4) / 128;
#else
            w = p->unk4 * (0x100 - pos.unk4) / 128;
#endif
            if (e->unk2 & 0x400) {
                s32 m = e->unk2 & 0xFF;

                if (D_80106158 < m) {
                    w = w * D_80106158 / m;
                }
            }
            if (pos.unk3 == 0) {
                w = w * 480 / 320;
            }
#ifdef TARGET_PC
            /* PC: MenuPicture names the width and the height. */
            func_800DB2A4_ovl1(&g, img, 0, pos.x, pos.y, p->width, p->height, w,
                               p->height * (0x100 - pos.unk4) / 128 + 1, p->width, pos.unk3 * 10);
#else
            func_800DB2A4_ovl1(&g, img, 0, pos.x, pos.y, p->unk4, p->unk6, w, p->unk6 * (0x100 - pos.unk4) / 128 + 1, p->unk4, pos.unk3 * 10);
#endif
        }
        st++;
        e++;
    }
    *arg0 = g;
}
