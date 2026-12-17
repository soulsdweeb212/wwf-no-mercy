#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares the display list D_80045830 and the palette D_80045860 */
typedef struct { u32 w0, w1; } G;
extern char D_45830[], D_45860[];
#endif

/* func_8000A3B8 - name: gfxLoadTextPalette(gfx)
 *
 * Writes at *gfx a call of the display list D_45830 (the texts' drawing modes) and the commands that load the texts'
 * 16-colour palette, D_45860, into the texture memory; moves *gfx past them.
 *
 * Terms:
 *   D_45830, D_45860  physical addresses (the address less 0x80000000) of a list of six commands at 0x80045830 and
 *                     of a palette at 0x80045860, in the main program's data.
 */
#ifdef TARGET_PC
/* PC: the commands are port.h's Gfx, and an address goes into a command through DL_ADDR. The N64 writes the physical
 * addresses D_45830 and D_45860 (the address less 0x80000000); the PC names the list and the palette by their
 * addresses in memory (port_decls.h). */
void func_8000A3B8(Gfx **arg0) {
    Gfx *g = *arg0;
    Gfx *a = g++;
    Gfx *b = g++;
    Gfx *c = g++;
    Gfx *d = g++;
    Gfx *e = g++;
    Gfx *f = g++;
    Gfx *h = g++;

    a->w0 = 0xDE000000; /* DL: call the list D_80045830 */
    a->w1 = DL_ADDR(D_80045830);
    b->w0 = 0xFD100000; /* SETTIMG: the palette, RGBA 16-bit */
    b->w1 = DL_ADDR(D_80045860);
    c->w0 = 0xE8000000; /* TILESYNC */
    c->w1 = 0;
    d->w0 = 0xF5000100; /* SETTILE: tile 7 at TMEM 0x100, where the palette goes */
    d->w1 = 0x07000000;
    e->w0 = 0xE6000000; /* LOADSYNC */
    e->w1 = 0;
    f->w0 = 0xF0000000; /* LOADTLUT: tile 7, 16 colours */
    f->w1 = 0x0703C000;
    h->w0 = 0xE7000000; /* PIPESYNC */
    h->w1 = 0;
    *arg0 = g;
}
#else
void func_8000A3B8(G **arg0) {
    G *g = *arg0;
    G *a = g++;
    G *b = g++;
    G *c = g++;
    G *d = g++;
    G *e = g++;
    G *f = g++;
    G *h = g++;
    a->w0 = 0xDE000000; a->w1 = (u32)D_45830;
    b->w0 = 0xFD100000; b->w1 = (u32)D_45860;
    c->w0 = 0xE8000000; c->w1 = 0;
    d->w0 = 0xF5000100; d->w1 = 0x07000000;
    e->w0 = 0xE6000000; e->w1 = 0;
    f->w0 = 0xF0000000; f->w1 = 0x0703C000;
    h->w0 = 0xE7000000; h->w1 = 0;
    *arg0 = g;
}
#endif
