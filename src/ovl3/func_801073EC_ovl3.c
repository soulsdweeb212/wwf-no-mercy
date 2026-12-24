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

/* func_801073EC_ovl3 - name: setSideColour(entry, screen)
 *
 * Writes an environment colour (SETENVCOLOR) into the menus' display list D_80155630: on the screens 0x1A and 0x1B by
 * D_80104CFC (1 blue 0x007FFF, 2 yellow, 3 green), otherwise, and for any other value, red.
 *
 * Terms:
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 *   screen       one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the
 *                one shown.
 *
 * Worth knowing:
 *   - D_80104CFC is set by func_8010F194_ovl3 from the chosen match slot's byte +3 (inferred: the side it is on).
 *   - The first parameter is not read.
 */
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
