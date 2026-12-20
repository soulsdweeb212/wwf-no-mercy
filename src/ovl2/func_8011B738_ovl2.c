#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: the records are port_decls.h's SceneQuad (D_8014B730), whose node takes more room on the PC. */
typedef SceneQuad Slot;
#else
typedef struct {
    u8 pad0[0x174];
    f32 unk174;
} Slot;
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))

#ifndef TARGET_PC /* on PC, port_decls.h declares D_801056D4[4]: this file uses entries 0 to 2 */
extern s16 D_801056D4[3];
#endif

/* func_8011B738_ovl2 - name: setQuadColour(cmd, quad)
 *
 * Writes the colour command (0xFA) of a quad: the scene's light colour D_801056D4 brightened, with an alpha that rises
 * and falls with the quad's scale (+0x174, 0.5 to 2).
 */
void func_8011B738_ovl2(Gfx *arg0, Slot *arg1) {
    s32 c[3];
    s32 a;
    s32 i;

    if (arg1->unk174 < 1.0) {
        a = (arg1->unk174 - 0.5) * 196.0 * 2.0;
    } else if (arg1->unk174 > 1.5) {
        a = (0.5 - (arg1->unk174 - 1.5)) * 196.0 * 2.0;
    } else {
        a = 0xC4;
    }
    for (i = 0; i < 3; i++) {
        if (D_801056D4[i] >= 0x80) {
            c[i] = 0xFF;
        } else {
            c[i] = D_801056D4[i] + 0x80;
        }
    }
    arg0->w0 = 0xFA000000;
    arg0->w1 = _SHIFTL(c[0], 24, 8) | _SHIFTL(c[1], 16, 8) | _SHIFTL(c[2], 8, 8) | _SHIFTL(a, 0, 8);
}
