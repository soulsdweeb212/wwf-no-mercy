#include "common.h"

#ifdef TARGET_PC
/* PC: a command is port.h's Gfx. */
typedef Gfx G;
#else
typedef struct G_8001AEE0 { u32 w0, w1; } G;
#endif
extern u16 D_80047EB2;

void func_8001AEE0(G *g) {
    { G *_g = g++; _g->w0 = 0xE200001C; _g->w1 = 0x504240; }
    if (D_80047EB2 == 0) {
        { G *_g = g++; _g->w0 = 0xFCFFC3FF; _g->w1 = 0xFF84FE7F; }
        { G *_g = g++; _g->w0 = 0xE3000A01; _g->w1 = 0; }
    } else {
        { G *_g = g++; _g->w0 = 0xFCFFC2A3; _g->w1 = 0xF00CFE3F; }
        { G *_g = g++; _g->w0 = 0xE3000A01; _g->w1 = 0x100000; }
    }
}
