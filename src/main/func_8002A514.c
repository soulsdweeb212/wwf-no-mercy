#include "common.h"

typedef struct Chan {
    char pad0[0x24];
    f32 unk24;
    char pad28[0x44];
    f32 unk6C;
    f32 unk70;
} Chan;

extern f64 D_80055F40;

u8 *func_8002A514(Chan *chan, u8 *p) {
    f32 volume;

    volume = (f32) *p * D_80055F40;
    chan->unk6C = volume;
    chan->unk24 = chan->unk70 * volume;
    return p + 1;
}
