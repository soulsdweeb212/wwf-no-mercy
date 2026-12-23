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
void func_8014216C_ovl5(LayerObject *object) {
    object->angle += object->unk108[LAYER_DANGLE];
    if (object->angle >= 6.283185307179586) {
        object->angle -= 6.283185307179586;
    }
    if (object->angle < 0.0f) {
        object->angle += 6.283185307179586;
    }
}
#else
void func_8014216C_ovl5(Obj *arg0) {
    arg0->angle += arg0->dAngle;
    if (arg0->angle >= 6.283185307179586) {
        arg0->angle -= 6.283185307179586;
    }
    if (arg0->angle < 0.0f) {
        arg0->angle += 6.283185307179586;
    }
}
#endif
