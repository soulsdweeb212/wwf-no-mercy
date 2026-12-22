#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct { u32 w0, w1; } Gfx;
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define gDPSetEnvColor(pkt, r, g, b, a) { \
    Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = 0xFB000000; \
    _g->w1 = _SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8); }

extern Gfx *D_80155630;
extern s32 D_80104CFC;

void func_801073EC_ovl3(s32 arg0, s32 arg1) {
    s32 n = 0;

    if (arg1 == 0x1A || arg1 == 0x1B) {
        n = D_80104CFC;
    }
    switch (n) {
        case 1:
            gDPSetEnvColor(D_80155630++, 0, 0x7F, 0xFF, 0xFF);
            break;
        case 2:
            gDPSetEnvColor(D_80155630++, 0xFF, 0xFF, 0, 0xFF);
            break;
        case 3:
            gDPSetEnvColor(D_80155630++, 0, 0xFF, 0, 0xFF);
            break;
        default:
            gDPSetEnvColor(D_80155630++, 0xFF, 0, 0, 0xFF);
            break;
    }
}
