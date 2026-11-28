#include "common.h"

typedef struct { u16 *p; s32 a, b, c; } E38;
extern E38 D_80047124[];
extern s32 D_80047E90;
extern u8 D_80097FE1[];
extern s32 func_8000A690();
extern s32 func_8000A958();
extern s32 func_8000A9A8(s32);

s32 func_8000AE38(u32 a) {
    s32 r;
    if (a - 0x54 < 0x12) {
        r = a + 0xAAD;
    } else if (a - 1 < 0x53) {
        r = *D_80047124[a].p;
    } else {
        r = 0;
    }
    return r;
}

s32 func_8000AA24(void) {
    if (D_80047E90 != 0) {
        return func_8000A9A8(func_8000A958());
    }
    return D_80097FE1[func_8000A690() * 0x114];
}
