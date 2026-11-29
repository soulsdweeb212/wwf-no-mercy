#include "common.h"

f32 func_8012EA74(void *, void *);
extern f64 D_80151760;
extern s8 D_800BD929;
extern s16 D_8014DCA4[];

s32 func_801384A0(u8 *a, u8 *b) {
    return func_8012EA74(a + 0x120, b + 0x120) < D_80151760;
}

