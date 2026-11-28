#include "common.h"

void func_800067CC(s32, s32);
void func_80006B40(s32, s32);
f32 func_800054E0(f32);
extern u8 D_80043650[];
extern u8 D_8006330C[];
extern u16 D_8006331C;

void func_80005EC0(s32 a, s32 b, s32 c, s32 d);

f32 func_800055D8(f32 x, f32 y) {
    if (x == 0.0) {
        if (y >= 0.0) {
            return 0.0f;
        }
        return 3.1415927f;
    }
    if (x >= 0.0) {
        return 1.5707963267948966 - func_800054E0(y / x);
    }
    return -(func_800054E0(y / x) + 1.5707963267948966);
}


