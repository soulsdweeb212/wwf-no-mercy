#include "common.h"

typedef struct { u32 w0, w1; } G;
extern char D_45830[], D_45860[];

/* func_8000A3B8 - name: gfxLoadTextPalette(gfx)
 *
 * Writes at *gfx a call of the display list D_45830 (the texts' drawing modes) and the commands that load the texts'
 * 16-colour palette, D_45860, into the texture memory; moves *gfx past them.
 *
 * Terms:
 *   D_45830, D_45860  physical addresses (the address less 0x80000000) of a list of six commands at 0x80045830 and
 *                     of a palette at 0x80045860, in the main program's data.
 */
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
