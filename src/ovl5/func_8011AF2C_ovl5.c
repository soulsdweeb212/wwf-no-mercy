#include "common.h"

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
s32 func_801409D4_ovl5();
s32 func_80036110(void);
extern u8 D_8016D9E0;
extern s32 D_80147950;
extern s32 D_80147954;

void func_8011AF2C_ovl5(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Arg a;
    f32 sx;
    f32 sy;
    f32 size;
    s32 id;

    if (D_8016D9E0 != 0) {
        return;
    }
    a.n = 0xF;
    if (arg2 != 0) {
        size = func_80036110() % 20 + 10.0f;
        id = D_80147954;
        sx = a.x = 1.0f;
        a.y = size;
        sy = 0.0f;
    } else {
        size = func_80036110() % 20 + 15.0f;
        id = D_80147950;
        sy = a.y = 1.0f;
        a.x = size;
        sx = 0.0f;
    }
    func_801409D4_ovl5(0, id, 2, arg0, arg1, 0);
    func_801409D4_ovl5(0, id, 6, &sx, &sy, 0);
    func_801409D4_ovl5(0, id, 0xE, &a, 0, 0);
    switch (arg3) {
    case 0:
        if (arg2 != 0) {
            a.x = arg0;
            a.y = arg1 + size * 5.0f - 5.0f;
            func_801409D4_ovl5(0, id, 0xB, &a, 0, 0);
        }
        break;
    case 1:
        if (arg2 == 0) {
            a.x = arg0 - size * 5.0f + 5.0f;
            a.y = arg1;
            func_801409D4_ovl5(0, id, 0xB, &a, 0, 0);
        }
        break;
    case 2:
        if (arg2 != 0) {
            a.x = arg0;
            a.y = arg1 - size * 5.0f + 5.0f;
            func_801409D4_ovl5(0, id, 0xB, &a, 0, 0);
        }
        break;
    case 3:
        if (arg2 == 0) {
            a.x = arg0 + size * 5.0f - 5.0f;
            a.y = arg1;
            func_801409D4_ovl5(0, id, 0xB, &a, 0, 0);
        }
        break;
    }
    func_801409D4_ovl5(0, id, 0xF, a.n, 0, 0);
    func_801409D4_ovl5(0, id, 0, 5, 0, 0);
    if (arg2 != 0) {
        if (++D_80147954 >= 0x17) {
            D_80147954 = 0x11;
        }
    } else {
        if (++D_80147950 >= 0x11) {
            D_80147950 = 0xB;
        }
    }
}
