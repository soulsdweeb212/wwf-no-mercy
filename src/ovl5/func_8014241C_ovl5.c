#include "common.h"

typedef struct Obj {
    char pad0[0xF8];
    f32 unkF8;
    f32 unkFC;
    char pad100[0x14];
    f32 unk114;
} Obj;

extern f64 D_8014DED0;

f32 func_80036460(f32);

void func_8014241C_ovl5(Obj *obj) {
    f32 angle;

    angle = obj->unk114 + D_8014DED0;
    obj->unk114 = angle;
    if (angle >= 6.2831855f) {
        obj->unk114 = angle - 6.2831855f;
    }
    obj->unkF8 = func_80036460(obj->unk114) * 0.1f + 1.0f;
    obj->unkFC = func_80036460(obj->unk114) * 0.1f + 1.0f;
}
