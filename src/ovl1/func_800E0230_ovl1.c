#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct { u32 w0, w1; } G;
#endif

/* func_800E0230_ovl1 - name: gfxSetPictureImage(dl, is8Bit, width, texels, palette)
 *
 * Loads the palette as func_800DF994_ovl1 does, then sets the texels as the texture image and tile 0's format, but
 * loads no texels (inferred: the caller loads the part it draws, with a LOADTILE of its own).
 */
#ifdef TARGET_PC
/* PC: the texels and the palette are pointers (u32 on the N64), and dl is a cursor of port.h's Gfx. Each
 * command is written as the N64 writes it, one word to a line. */
void func_800E0230_ovl1(Gfx **dl, s32 f, s32 w, u8 *texels, u16 *palette) {
    Gfx *d;
    Gfx *g = *dl;

    if (f) {
        s32 v = w >> 1;
        d = g++;
        d->w0 = 0xFD100000; /* SETTIMG: the palette, RGBA 16-bit */
        d->w1 = DL_ADDR(palette);
        d = g++;
        d->w0 = 0xE8000000; /* TILESYNC */
        d->w1 = 0;
        d = g++;
        d->w0 = 0xF5000100; /* SETTILE: tile 7 at TMEM 0x100, where the palette goes */
        d->w1 = 0x07000000;
        d = g++;
        d->w0 = 0xE6000000; /* LOADSYNC */
        d->w1 = 0;
        d = g++;
        d->w0 = 0xF0000000; /* LOADTLUT: tile 7, 256 colours */
        d->w1 = 0x073FC000;
        d = g++;
        d->w0 = 0xE7000000; /* PIPESYNC */
        d->w1 = 0;
        d = g++;
        d->w0 = ((v - 1) & 0xFFF) | 0xFD500000; /* SETTIMG: the texels, CI 16-bit */
        d->w1 = DL_ADDR(texels);
        d = g++;
        d->w0 = 0xF5500000; /* SETTILE: tile 7, CI 16-bit */
        d->w1 = 0x07000000;
        d = g++;
        d->w0 = (((v + 7) >> 3 & 0x1FF) << 9) | 0xF5480000; /* SETTILE: tile 0, CI 8-bit */
        d->w1 = 0;
    } else {
        d = g++;
        d->w0 = 0xFD100000; /* SETTIMG: the palette, RGBA 16-bit */
        d->w1 = DL_ADDR(palette);
        d = g++;
        d->w0 = 0xE8000000; /* TILESYNC */
        d->w1 = 0;
        d = g++;
        d->w0 = 0xF5000100; /* SETTILE: tile 7 at TMEM 0x100, where the palette goes */
        d->w1 = 0x07000000;
        d = g++;
        d->w0 = 0xE6000000; /* LOADSYNC */
        d->w1 = 0;
        d = g++;
        d->w0 = 0xF0000000; /* LOADTLUT: tile 7, 16 colours */
        d->w1 = 0x0703C000;
        d = g++;
        d->w0 = 0xE7000000; /* PIPESYNC */
        d->w1 = 0;
        d = g++;
        d->w0 = (((w >> 2) - 1) & 0xFFF) | 0xFD500000; /* SETTIMG: the texels, CI 16-bit */
        d->w1 = DL_ADDR(texels);
        d = g++;
        d->w0 = 0xF5500000; /* SETTILE: tile 7, CI 16-bit */
        d->w1 = 0x07000000;
        d = g++;
        d->w0 = ((((w >> 1) + 7) >> 3 & 0x1FF) << 9) | 0xF5400000; /* SETTILE: tile 0, CI 4-bit */
        d->w1 = 0;
    }
    *dl = g;
}
#else
void func_800E0230_ovl1(G **dl, s32 f, s32 w, u32 t, u32 p) {
    G *g = *dl;

    if (f) {
        s32 v = w >> 1;
        { G *d = g++; d->w0 = 0xFD100000; d->w1 = p - 0x80000000; }
        { G *d = g++; d->w0 = 0xE8000000; d->w1 = 0; }
        { G *d = g++; d->w0 = 0xF5000100; d->w1 = 0x07000000; }
        { G *d = g++; d->w0 = 0xE6000000; d->w1 = 0; }
        { G *d = g++; d->w0 = 0xF0000000; d->w1 = 0x073FC000; }
        { G *d = g++; d->w0 = 0xE7000000; d->w1 = 0; }
        { G *d = g++; d->w0 = ((v - 1) & 0xFFF) | 0xFD500000; d->w1 = t - 0x80000000; }
        { G *d = g++; d->w0 = 0xF5500000; d->w1 = 0x07000000; }
        { G *d = g++; d->w0 = (((v + 7) >> 3 & 0x1FF) << 9) | 0xF5480000; d->w1 = 0; }
    } else {
        { G *d = g++; d->w0 = 0xFD100000; d->w1 = p - 0x80000000; }
        { G *d = g++; d->w0 = 0xE8000000; d->w1 = 0; }
        { G *d = g++; d->w0 = 0xF5000100; d->w1 = 0x07000000; }
        { G *d = g++; d->w0 = 0xE6000000; d->w1 = 0; }
        { G *d = g++; d->w0 = 0xF0000000; d->w1 = 0x0703C000; }
        { G *d = g++; d->w0 = 0xE7000000; d->w1 = 0; }
        { G *d = g++; d->w0 = (((w >> 2) - 1) & 0xFFF) | 0xFD500000; d->w1 = t - 0x80000000; }
        { G *d = g++; d->w0 = 0xF5500000; d->w1 = 0x07000000; }
        { G *d = g++; d->w0 = ((((w >> 1) + 7) >> 3 & 0x1FF) << 9) | 0xF5400000; d->w1 = 0; }
    }
    *dl = g;
}
#endif
