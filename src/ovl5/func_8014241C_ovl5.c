#include "common.h"

#ifndef TARGET_PC /* on PC, the object is port_decls.h's LayerObject */
typedef struct Obj {
    char pad0[0xF8];
    f32 unkF8;
    f32 unkFC;
    char pad100[0x14];
    f32 unk114;
} Obj;
#endif

extern f64 D_8014DED0;

f32 func_80036460(f32);

#ifdef TARGET_PC
/* PC: the object is a LayerObject (port_decls.h); this effect keeps an angle in its N64 +0x114. */
void func_8014241C_ovl5(LayerObject *object) {
    f32 angle;

    angle = object->unk108[LAYER_DSCALEX] + D_8014DED0;
    object->unk108[LAYER_DSCALEX] = angle;
    if (angle >= 6.2831855f) {
        object->unk108[LAYER_DSCALEX] = angle - 6.2831855f;
    }
    object->scaleX = func_80036460(object->unk108[LAYER_DSCALEX]) * 0.1f + 1.0f;
    object->scaleY = func_80036460(object->unk108[LAYER_DSCALEX]) * 0.1f + 1.0f;
}
#else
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
#endif
