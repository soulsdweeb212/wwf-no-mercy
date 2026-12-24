#include "common.h"

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
} Obj;

typedef struct {
    u8 pad0[0x98];
    struct {
        u16 unk0;
        u8 pad2[0x32];
    } unk98[1];
} Save;

extern Save D_800A3E48;

/* func_80120918_ovl3 - name: drawStars(gfx, part)
 *
 * Draws nothing: what is left of a drawing of up to six marks (inferred from n, between 0 and 5 from D_800A3E48's
 * +0x98 rows) is an empty loop.
 */
void func_80120918_ovl3(s32 *arg0, Obj *arg1) {
    s32 g;
    s32 n;
    s32 x;

    g = *arg0;
    n = D_800A3E48.unk98[arg1->unk60 & 0x7F].unk0;
    if (n != 0) {
        if (n >= 7U) {
            n = 5;
        } else {
            n--;
        }
        /* x is never used; the empty loop and this test are what is left of some drawing code */
        if (arg1->unk60 & 0x80) {
            x = n * 14;
        } else {
            x = n * 28;
        }
        while (n >= 0) {
            n--;
        }
        *arg0 = g;
    }
}
