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

void func_8000AD94(s32 a, s32 b);

void func_8000ADC8(s32 a, s32 b) {
    func_8000ABC8(func_8000B5E8(), 0, b);
}


