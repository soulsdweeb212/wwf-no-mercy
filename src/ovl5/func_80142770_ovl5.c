#include "common.h"

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Vtx;

typedef struct {
    u8 *unk0;
    u16 *unk4;
} Image;

#ifndef TARGET_PC /* on PC, the object is port_decls.h's LayerObject */
typedef struct {
    u8 pad0[0x14];
    Vtx *vtx;
    u8 pad18[8];
    u8 unk20;
    u8 pad21[2];
    s8 unk23;
    u8 pad24[0xC0];
    Image image;
    f32 x;
    f32 y;
    f32 angle;
    f32 scaleX;
    f32 scaleY;
    f32 alpha;
    s32 flags;
    f32 dx;
    f32 dy;
    f32 dAngle;
    f32 dScaleX;
    f32 dScaleY;
    f32 dAlpha;
    f32 toX;
    f32 toY;
    f32 toScaleX;
    f32 toScaleY;
    u8 pad130[0xC];
} Obj;
#endif

f32 func_80036460(f32);
f32 func_80034EF0(f32);

#ifdef TARGET_PC
/* PC: the object is a LayerObject (port_decls.h), its fields by name. */
void func_80142770_ovl5(LayerObject *object) {
    if (!(object->unk104 & 0xC)) {
        object->x = func_80034EF0(object->unk108[LAYER_DX]);
        object->y = func_80036460(object->unk108[LAYER_DX] * 2.0f) * object->unk108[LAYER_DY];
        object->x = object->x * 120.0f + 160.0f;
        object->y = object->y * 60.0f + 120.0f;
        object->unk108[LAYER_DX] += 0.03141593f;
        if (object->unk108[LAYER_DX] >= 6.2831855f) {
            object->unk108[LAYER_DX] -= 6.2831855f;
        }
    }
}
#else
void func_80142770_ovl5(Obj *arg0) {
    if (!(arg0->flags & 0xC)) {
        arg0->x = func_80034EF0(arg0->dx);
        arg0->y = func_80036460(arg0->dx * 2.0f) * arg0->dy;
        arg0->x = arg0->x * 120.0f + 160.0f;
        arg0->y = arg0->y * 60.0f + 120.0f;
        arg0->dx += 0.03141593f;
        if (arg0->dx >= 6.2831855f) {
            arg0->dx -= 6.2831855f;
        }
    }
}
#endif
