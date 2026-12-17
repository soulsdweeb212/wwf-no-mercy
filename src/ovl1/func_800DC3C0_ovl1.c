#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DACD8_ovl1 */
void func_800DACD8_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
#ifdef TARGET_PC
/* PC: the types of func_800DB9E8_ovl1's definition (the texels are a pointer there, an s32 here). */
void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);
#else
void func_800DB9E8_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0680_ovl1 and D_800F3780 */
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);
extern u8 D_F3780[];
#endif

/* func_800DC3C0_ovl1 - name: drawPicture(gfx, key, x, y, scale, unused, flags)
 *
 * Draws the picture key (found with func_800E0680_ovl1) at (x, y), at scale / 256 of its size; a scale of 0 draws
 * nothing, and nothing is drawn while the picture is not loaded. It calls overlay 1's settings for pictures (the
 * display list D_F3780) and loads the palette: 16 entries for a 4-bit picture, 256 for an 8-bit one (header byte
 * +0x08). With flag 0x20 the picture is drawn at its own size as texture rectangles, texture perspective off
 * (func_800DACD8_ovl1); otherwise scaled, its width also by 480 / 320, with texture perspective on
 * (func_800DB9E8_ovl1). Flags 0x800 and 0x400 centre it on x and y; 0x100 and 0x200 put its right or bottom edge
 * there.
 *
 * Terms:
 *   picture   a TEX resource: a 16-byte header (+0x04 width, +0x06 height, +0x08 bits per texel, +0x0A palette
 *             entries), its palette, then its texels (func_800E0660_ovl1).
 *
 * Worth knowing:
 *   - The sixth argument is not read.
 */
#ifdef TARGET_PC
/* PC: key is a MenuKey, the picture's header a MenuPicture, and its texels and palette pointers (s32 on the N64),
 * whose addresses go into the commands whole. */
void func_800DC3C0_ovl1(Gfx **arg0, MenuKey key, s16 arg2, s16 arg3, s16 arg4, s32 arg5, u16 arg6) {
    u8 *texels;
    u16 *palette;
    Gfx *g = *arg0;
    MenuPicture *picture = func_800E0680_ovl1(key, &texels, &palette);
    s32 w;
    s32 h;

    (void)arg5; /* not read, as on the N64 */
    if (picture == NULL) {
        return;
    }
    if (arg4 != 0) {
        if (arg6 & 0x20) {
            w = picture->width;
        } else {
            w = picture->width * arg4 / 256 * 480 / 320;
        }
        h = picture->height * arg4 / 256;
        if (arg6 & 0x800) {
            arg2 -= w / 2;
        } else if (arg6 & 0x100) {
            arg2 -= w;
        }
        if (arg6 & 0x400) {
            arg3 -= h / 2;
        } else if (arg6 & 0x200) {
            arg3 -= h;
        }
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
        switch (picture->bitsPerTexel) {
        case 4:
            port_dl_write_addr(g++, 0xFD100000, palette); /* SETTIMG: the palette, RGBA 16-bit */
            GW(g++, 0xE8000000, 0);                /* TILESYNC */
            GW(g++, 0xF5000100, 0x07000000);       /* SETTILE: tile 7 at TMEM 0x100, where the palette goes */
            GW(g++, 0xE6000000, 0);                /* LOADSYNC */
            GW(g++, 0xF0000000, 0x0703C000);       /* LOADTLUT: tile 7, 16 colours */
            GW(g++, 0xE7000000, 0);                /* PIPESYNC */
            break;
        case 8:
            port_dl_write_addr(g++, 0xFD100000, palette); /* SETTIMG: the palette, RGBA 16-bit */
            GW(g++, 0xE8000000, 0);                /* TILESYNC */
            GW(g++, 0xF5000100, 0x07000000);       /* SETTILE: tile 7 at TMEM 0x100, where the palette goes */
            GW(g++, 0xE6000000, 0);                /* LOADSYNC */
            GW(g++, 0xF0000000, 0x073FC000);       /* LOADTLUT: tile 7, 256 colours */
            GW(g++, 0xE7000000, 0);                /* PIPESYNC */
            break;
        }
        if (arg6 & 0x20) {
            GW(g++, 0xE3000C00, 0); /* SETOTHERMODE_H: texture perspective off */
            func_800DACD8_ovl1(&g, texels, picture->bitsPerTexel == 8, arg2, arg3, picture->width, picture->height,
                               picture->width, picture->height);
        } else {
            GW(g++, 0xE3000C00, 0x80000); /* SETOTHERMODE_H: texture perspective on */
            func_800DB9E8_ovl1(&g, texels, picture->bitsPerTexel == 8, arg2, arg3, picture->width, picture->height, w,
                               h, picture->width);
        }
        *arg0 = g;
    }
}
#else
void func_800DC3C0_ovl1(Gfx **arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, u16 arg6) {
    s32 img;
    s32 pal;
    Gfx *g = *arg0;
    Tex *p = func_800E0680_ovl1(arg1, &img, &pal);
    s32 w;
    s32 h;

    if (p == NULL) {
        return;
    }
    if (arg4 != 0) {
        if (arg6 & 0x20) {
            w = p->unk4;
        } else {
            w = p->unk4 * arg4 / 256 * 480 / 320;
        }
        h = p->unk6 * arg4 / 256;
        if (arg6 & 0x800) {
            arg2 -= w / 2;
        } else if (arg6 & 0x100) {
            arg2 -= w;
        }
        if (arg6 & 0x400) {
            arg3 -= h / 2;
        } else if (arg6 & 0x200) {
            arg3 -= h;
        }
        GW(g++, 0xDE000000, D_F3780);
        switch (p->unk8) {
        case 4:
            GW(g++, 0xFD100000, pal - 0x80000000);
            GW(g++, 0xE8000000, 0);
            GW(g++, 0xF5000100, 0x07000000);
            GW(g++, 0xE6000000, 0);
            GW(g++, 0xF0000000, 0x0703C000);
            GW(g++, 0xE7000000, 0);
            break;
        case 8:
            GW(g++, 0xFD100000, pal - 0x80000000);
            GW(g++, 0xE8000000, 0);
            GW(g++, 0xF5000100, 0x07000000);
            GW(g++, 0xE6000000, 0);
            GW(g++, 0xF0000000, 0x073FC000);
            GW(g++, 0xE7000000, 0);
            break;
        }
        if (arg6 & 0x20) {
            GW(g++, 0xE3000C00, 0);
            func_800DACD8_ovl1(&g, img, p->unk8 == 8, arg2, arg3, p->unk4, p->unk6, p->unk4, p->unk6);
        } else {
            GW(g++, 0xE3000C00, 0x80000);
            func_800DB9E8_ovl1(&g, img, p->unk8 == 8, arg2, arg3, p->unk4, p->unk6, w, h, p->unk4);
        }
        *arg0 = g;
    }
}
#endif
