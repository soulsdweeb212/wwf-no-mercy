#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: Range is port_decls.h's MenuRange, which the functions declared there take. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

#ifdef TARGET_PC
/* PC: Tex is a drawn text's entry, port_decls.h's TextSlot (unk10 is its width). */
typedef TextSlot Tex;
#else
typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;
#endif

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    s16 unk108;
} Game;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern Game D_800A9478;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
Tex *func_800DF3BC_ovl1(s32, s32);
#endif
void func_800DAC40_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CD58_ovl3 and func_8011CE80_ovl3 */
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);
#endif

/* func_8012A964_ovl3 - name: drawCentredText(gfx, key, x, y, flags)
 *
 * Draws text key in a 48 by 16 box centred on (x, y), fitted to 0x78 or 0x50 pixels (bit 0x8000 of flags).
 *
 * Worth knowing:
 *   - No C file calls it (inferred).
 */
void func_8012A964_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Range x;
    Range y;
    Gfx *g;
    Tex *t;

    g = *arg0;
    x.min = arg2 - 0x18;
    y.min = arg3 - 8;
    x.max = arg2 + 0x18;
    y.max = arg3 + 8;
    GW(g++, 0xE7000000, 0);
    t = func_800DF3BC_ovl1(arg1, arg4 & 0xFFFE);
    if (t != NULL) {
        if (arg4 & 1) {
            func_800DAC40_ovl1(D_800A9478.unk108, &x, &y);
        }
        func_8011CE80_ovl3(&g, t, &x, &y, 4, func_8011CD58_ovl3(t, &x, (arg4 & 0x8000) ? 0x78 : 0x50));
        *arg0 = g;
    }
}
