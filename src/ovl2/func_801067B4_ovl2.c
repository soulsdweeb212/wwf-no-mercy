#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk80105900;

void func_800015B4(Unk80105900 *, s32, f32, f32, f32);
s32 func_80106FF0_ovl2(Unk80105900 *);
extern Unk80105900 D_80105900;

void func_801067B4_ovl2(void) {
    func_800015B4(&D_80105900, 0, 0.0f, 0.0f, 0.0f);
    D_80105900.unk4 = func_80106FF0_ovl2(&D_80105900);
}
