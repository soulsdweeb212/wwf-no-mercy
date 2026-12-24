#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0, w1;
} Gfx;
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gDPSetPrimColor(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8); \
    _g->w1 = _SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8); }

/* func_8011BD90_ovl3 - name: setPrimColor(command, r, g, b, a)
 *
 * Writes one G_SETPRIMCOLOR command at `command` with the colour (r, g, b, a).
 */
void func_8011BD90_ovl3(Gfx *dl, s32 r, s32 g, s32 b, s32 a) {
    gDPSetPrimColor(dl, 0, 0, r, g, b, a);
}
