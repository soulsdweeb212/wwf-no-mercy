#include "common.h"

void func_800067CC(s32, s32);
void func_80006B40(s32, s32);
f32 func_800054E0(f32);
extern u8 D_80043650[];
extern u8 D_8006330C[];
extern u16 D_8006331C;

void func_80005EC0(s32 a, s32 b, s32 c, s32 d) {
    func_800067CC(a, b);
    func_80006B40(c, d);
}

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

s32 func_8000516C(u32 a, u32 b) {
    if ((a & 0x1F) != 0) return 0;
    if ((b & 0x1F) != 0) return 0;
    return !((a >> 31) | ((a + b) > 0xBFFF));
}

s32 func_80004FE0(void) {
    s32 i = 0;
    do {
        if (D_8006330C[i] != D_80043650[i]) break;
        i++;
    } while (i < 11);
    if (i == 11) {
        return D_8006331C == 0x3738;
    }
    return 0;
}
