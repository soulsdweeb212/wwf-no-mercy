#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct { u32 w0, w1; } Gfx;
#endif
#ifdef TARGET_PC
/* PC: f4 is the vertices' address (port_decls.h, MeshPart). */
typedef struct { u8 pad0; s8 count; s8 off; u8 pad3; void *f4; Gfx *gp; } S;
_Static_assert(offsetof(S, gp) == offsetof(MeshPart, tri), "S's layout");
#else
typedef struct { u8 pad0; s8 count; s8 off; u8 pad3; s32 f4; Gfx *gp; } S;
#endif
#define T(a) ((((a) * 2) & 0xFF))
#define V(a) ((((a) * 2) & 0xFF) << 8)

void func_8000C02C(S *arg0, u8 *p) {
    Gfx *g = arg0->gp;
    u32 i = 0;
    p += arg0->off * 8 + 8;
    { Gfx *_g = g++; _g->w0 = 0xD9FFF9FF; _g->w1 = 0; }
    { Gfx *_g = g++; _g->w0 = 0xD9FFFFFF; _g->w1 = 0x400; }
    for (; i < arg0->count - 1; i += 2) {
        Gfx *_g = g++;
        _g->w0 = (T(p[0]) << 16) | V(p[1]) | T(p[2]) | 0x06000000;
        _g->w1 = (T(p[3]) << 16) | V(p[4]) | T(p[5]);
        p += 6;
    }
    if (i < arg0->count) {
        Gfx *_g = g++;
        _g->w0 = (T(p[0]) << 16) | V(p[1]) | T(p[2]) | 0x05000000;
        _g->w1 = 0;
    }
    { Gfx *_g = g++; _g->w0 = 0xE7000000; _g->w1 = 0; }
    { Gfx *_g = g++; _g->w0 = 0xDF000000; _g->w1 = 0; }
}
