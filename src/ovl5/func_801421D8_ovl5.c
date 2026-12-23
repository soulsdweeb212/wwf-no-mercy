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

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

#ifdef TARGET_PC
/* PC: the object is a LayerObject (port_decls.h), its fields by name. */
void func_801421D8_ovl5(LayerObject *object) {
    object->x += object->unk108[LAYER_DX];
    object->y += object->unk108[LAYER_DY];
    if (ABS(object->unk108[LAYER_TOX] - object->x) < ABS(object->unk108[LAYER_DX]) || ABS(object->unk108[LAYER_TOY] - object->y) < ABS(object->unk108[LAYER_DY])) {
        object->x = object->unk108[LAYER_TOX];
        object->y = object->unk108[LAYER_TOY];
        object->unk104 &= ~1;
    }
}
#else
void func_801421D8_ovl5(Obj *arg0) {
    arg0->x += arg0->dx;
    arg0->y += arg0->dy;
    if (ABS(arg0->toX - arg0->x) < ABS(arg0->dx) || ABS(arg0->toY - arg0->y) < ABS(arg0->dy)) {
        arg0->x = arg0->toX;
        arg0->y = arg0->toY;
        arg0->flags &= ~1;
    }
}
#endif
