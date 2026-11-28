#include "common.h"

typedef struct { u16 *p; s32 a, b, c; } E38;
extern E38 D_80047124[];
extern s32 D_80047E90;
extern u8 D_80097FE1[];
extern s32 func_8000B5E8();
extern s32 func_8000ABC8(s32, s32, s32);
extern s32 func_8000A690();
extern s32 func_8000A958();
extern u8 func_8000A9A8(s32);

void func_8000AD94(s32 a, s32 b) {
    func_8000ABC8(func_8000B5E8(), 1, b);
}

void func_8000ADC8(s32 a, s32 b) {
    func_8000ABC8(func_8000B5E8(), 0, b);
}

u16 func_8000AE38(u32 a) {
    if (a - 0x54 < 0x12) {
        return a + 0xAAD;
    }
    if (a - 1 < 0x53) {
        return *D_80047124[a].p;
    }
    return 0;
}

u8 func_8000AA24(void) {
    if (D_80047E90 == 0) {
        return D_80097FE1[func_8000A690() * 0x114];
    }
    return func_8000A9A8(func_8000A958());
}
