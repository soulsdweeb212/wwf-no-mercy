/* func_80034618 - name: osContGetReadData(pads)
 *
 * The N64 library's "copy the controllers' last answers into the game's array": for each controller, 6 bytes at pads:
 * u16 buttons, s8 stick x, s8 stick y, u8 error (0 = it answered), u8 unused. The game's array is D_80063350
 * (func_80005818). The error is the top two bits of the third byte of the controller's answer; buttons and stick are
 * copied only when there is no error. */
#include "common.h"

/* identical to func_80023058 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_800A10E4;
typedef struct {
    u8 b0, b1, b2, b3;
    u16 f4;
    u8 b6, b7;
} Cmd8;

typedef struct {
    u16 f0;
    u8 f2;
    u8 f3;
    u8 f4;
} Rec6;

extern Cmd8 D_8009ECD0[];

/* D_8009ECD0: the controllers' raw answers, 8 bytes each, one per controller the loop counts. */
void func_80034618(u16 *out) {
    Rec6 *dst;
    Cmd8 *src;
    s32 i;

    dst = (Rec6 *)out;
    src = D_8009ECD0;
    for (i = 0; i < D_800A10E4; i++, src++, dst = (Rec6 *)((u8 *)dst + 6)) {
        Cmd8 t = *src;
        s32 v = (t.b2 & 0xC0) >> 4;
        dst->f4 = v;
        if (v == 0) {
            dst->f0 = t.f4;
            dst->f2 = t.b6;
            dst->f3 = t.b7;
        }
    }
}
