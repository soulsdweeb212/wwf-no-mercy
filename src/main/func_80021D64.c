#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct { u32 w0, w1; } Gfx;
#endif
extern u16 D_80047EB2;
#define CMD(g, a, b) { Gfx *_g = (g)++; _g->w0 = (a); _g->w1 = (b); }
#define TRI2(g, a, b, c, d, e, f) \
    CMD(g, ((((a) & 0xFF) << 16) | (((b) & 0xFF) << 8) | ((c) & 0xFF)) | 0x06000000, \
        (((d) & 0xFF) << 16) | (((e) & 0xFF) << 8) | ((f) & 0xFF))

/* func_80021D64 - name: writeRopeTriangles(list)
 *
 * Writes the triangle list of a rope piece (func_80021F38): which vertices make which triangles. Each of the three
 * ropes is two flat strips crossed like a "+": one standing up and one lying flat (func_80021B10), so it looks round
 * from any angle.
 * Settings: no culling (culling = skipping triangles that face away), render mode G_RM_OPA_SURF (solid) without a
 * depth test (a check that hides what is behind something already drawn).
 * Without a depth test, where two pieces meet the flat strip of the piece drawn later lies over the standing strip
 * of the other: a small dark triangle on a rope near the camera. It is in the original's picture too. */
void func_80021D64(Gfx *g) {
    s32 i;

    CMD(g, 0xD9FFF9FF, 0);
    CMD(g, 0xE200001C, 0x0F0A4000);
    if (D_80047EB2 == 0) {
#ifdef TARGET_PC /* on PC, a 32-bit command word */
        CMD(g, 0xFC45FE8B, (u32)-0x604);
#else
        CMD(g, 0xFC45FE8B, -0x604);
#endif
        CMD(g, 0xE3000A01, 0);
    } else {
        CMD(g, 0xFC45FEA3, 0xF00FF83F);
        CMD(g, 0xE3000A01, 0x100000);
    }
    for (i = 0; i < 3; i++) {
        TRI2(g, 4 + i * 8, 6 + i * 8, 0x1C + i * 8, 6 + i * 8, 0x1C + i * 8, 0x1E + i * 8);
        TRI2(g, i * 8, 2 + i * 8, 0x18 + i * 8, 2 + i * 8, 0x18 + i * 8, 0x1A + i * 8);
    }
    CMD(g, 0xE7000000, 0);
    CMD(g, 0xD9FFFFFF, 0x400);
    CMD(g, 0xDF000000, 0);
}
