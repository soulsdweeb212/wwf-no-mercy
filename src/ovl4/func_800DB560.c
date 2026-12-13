#include "common.h"

#ifdef TARGET_PC /* on PC, a command is port.h's Gfx: two pointer-wide words, 16 bytes */
typedef Gfx G;
#else
typedef struct G_800DB560 { u32 w0; u32 w1; } G;
#endif

void func_800DB560(G **p, s32 a1, s32 a2, s32 a3, s32 a4) {
    G *g = *p;
    G *g0 = g++;
    G *g1 = g++;
    G *g2 = g++;
    G *g3 = g++;
    G *g4 = g++;
    G *g5 = g++;
    g0->w0 = 0xFA000000;
    g0->w1 = 0x80;
    g1->w0 = 0xE200001C;
    g1->w1 = 0x504240;
    g2->w0 = 0xFCFFFFFF;
    g2->w1 = 0xFFFDF6FB;
    g3->w0 = 0xE3000A01;
    g3->w1 = 0;
    g4->w0 = 0xF6000000 | ((a3 & 0x3FF) << 14) | ((a4 & 0x3FF) << 2);
    g4->w1 = ((a1 & 0x3FF) << 14) | ((a2 & 0x3FF) << 2);
    g5->w0 = 0xE7000000;
    g5->w1 = 0;
    *p = g;
}
