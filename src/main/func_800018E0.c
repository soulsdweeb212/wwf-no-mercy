/* func_800018E0: turns one channel of a tint into the primitive and environment colour bytes that make it. Suggested
 * name: splitTintChannel(prim, env, value).
 *
 *     t = (value * 2) & 0xFF;
 *     if (value & 0x80) { *env = 0xFF; *prim = t; }     0x80..0xFF: towards white, by (value - 0x80) * 2
 *     else              { *env = 0;    *prim = ~t; }    0x00..0x7F: towards black, by 0xFF - value * 2
 *
 * In the tint mode (D_80047EB2 is 1) the material lists of model parts (func_8000F278, func_8000E784) use two cycles,
 * the second (ENVIRONMENT - COMBINED) * PRIMITIVE + COMBINED for the colour and COMBINED * PRIMITIVE for the alpha.
 * So for R, G and B 0x80 leaves the colour as it is, lower values darken it (0 black) and higher ones lighten it (0xFF
 * almost white); for the alpha only the primitive byte counts, and 0xFF keeps it almost whole. func_800028B4 sets the
 * two colours before it calls each mesh's list (that those lists are these material lists is inferred).
 * Only caller: func_80001918, once per channel. Only the low byte of value matters. */
#include "common.h"

struct E { s32 a, b, c, pad0[0x24/4-3], d, e; s16 f, g; s32 h, i; s32 pad[(0xB8-0x38)/4]; };
extern struct E *D_80060B90;
extern s16 D_800619B0;
void work_block_alloc(void);

void func_800018E0(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 t = (arg2 & 0xFF) * 2;
    if (arg2 & 0x80) {
        *arg1 = 0xFF;
        *arg0 = t;
        return;
    }
    *arg1 = 0;
    *arg0 = ~t;
}
