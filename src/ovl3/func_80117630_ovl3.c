#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0, w1;
} Gfx;
#endif

void func_80114294_ovl3(Gfx **, s32, s32, s32, s32, s32, u8);
extern s32 D_8014A5AC;
extern s32 D_8014A5B0;

/* func_80117630_ovl3 - name: drawBlinkingPicture(gfx)
 *
 * Draws picture 0x458B at a fixed place with an alpha that D_8014A5AC moves up and down between 1 and 0x28 (inferred:
 * a blinking "press start").
 */
void func_80117630_ovl3(Gfx **arg0) {
    Gfx *dl = *arg0;
    s32 a;

    if (D_8014A5B0 != 0) {
        D_8014A5AC++;
        if (D_8014A5AC > 0x28) {
            D_8014A5B0 = 0;
            D_8014A5AC = 0x28;
        }
    } else {
        D_8014A5AC--;
        if (D_8014A5AC <= 0) {
            D_8014A5B0 = 1;
            D_8014A5AC = 1;
        }
    }
    a = D_8014A5AC;
    if (a > 0x20) {
        a = 0xFF;
    } else {
        a *= 8;
    }
    if (a > 0xFF) {
        a = 0xFF;
    }
    func_80114294_ovl3(&dl, 0x458B, 0xAA, 0xB4, 0x136, 0xCB, a);
    *arg0 = dl;
}
