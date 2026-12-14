#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[8];
    s32 f14;
    u8 pad18[0x2C4 - 0x18];
    f32 f2C4[19];
    SLOT_OF(s8) f310;
    u8 pad314[0x358 - 0x314];
} W;
extern f64 D_80150A80;
extern W D_80159990[];
s32 func_8011CD3C(W *, s32);

s32 func_801161E8(s32 arg0) {
    if (D_80159990[arg0].f14 == 0x49) {
        if (D_80159990[arg0].f2C4[SLOT_PTR(s8, D_80159990[D_80159990[arg0].f8].f310)[0xC]] < D_80150A80) return 1;
    } else if (func_8011CD3C(&D_80159990[arg0], arg0 * 0x358) < 0x19) {
        return 1;
    }
    return 0;
}
