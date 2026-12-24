#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    u8 pad0[0x10];
} Vtx;

extern s32 D_8015833C;
extern s32 D_8014A4E0;
extern s32 D_80155654;
extern Vtx *D_80155650;
extern s32 D_80149FB0;
extern Vtx D_80155668[][8];

s32 func_8000AE78(s32);
void func_80113DB4_ovl3(Gfx **, Vtx *, u16, s32, s32, s32, s32, s32, s32, u8);

/* func_801144EC_ovl3 - name: drawWrestlerBackdrop(gfx, alpha, wrestler)
 *
 * Draws picture 0x459B as a box that grows with alpha (func_80113DB4_ovl3, shade 4 for a wrestler code below 0x41, else
 * 3), and while D_8015833C is set lets D_8014A4E0 count up to 16 and draws picture 0x459F over it, widening and fading
 * out (inferred: a flash). Takes its vertices from the frame's half of D_80155668 (D_80149FB0).
 */
void func_801144EC_ovl3(Gfx **arg0, s32 arg1, s32 arg2) {
    Gfx *g = *arg0;
    s32 kind;

    if (D_8015833C != 0) {
        D_8014A4E0++;
        if (D_8014A4E0 > 16) {
            D_8014A4E0 = 16;
        }
    } else {
        D_8014A4E0 = 0;
    }
    D_80155654 = 0;
    D_80155650 = D_80155668[D_80149FB0];
    kind = (func_8000AE78(arg2) < 0x41) ? 4 : 3;
    func_80113DB4_ovl3(&g, &D_80155650[D_80155654], 0x459B, 1, 0xC0 - arg1 * 0xB6 / 255, 0xC6 - arg1 * 0x1C / 255, 0xC0 + arg1 * 0xB6 / 255, 0xC6 + arg1 * 0x1C / 255, kind, 0x90);
    D_80155654 += 4;
    kind = func_8000AE78(arg2) < 0x41;
    if (D_8014A4E0 > 0 && D_8014A4E0 < 16) {
        s32 alpha;
        s32 n;
        s32 w;
        s32 h;

        if (D_8014A4E0 >= 10) {
            alpha = (15 - D_8014A4E0) * 0x33;
        } else {
            alpha = 0xFF;
        }
        if (alpha > 0xFF) {
            alpha = 0xFF;
        }
        n = D_8014A4E0;
        if (n > 10) {
            n = 10;
        }
        w = n * 0x4C;
        h = 48.0 - D_8014A4E0 * 1.5;
        func_80113DB4_ovl3(&g, &D_80155650[D_80155654], 0x459F, 9, 0x91 - w / 2, 0xC4 - h / 2, 0x91 + w / 2, 0xC4 + h / 2, kind, alpha);
    }
    *arg0 = g;
}
