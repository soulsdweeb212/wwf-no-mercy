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
void func_801422D8_ovl5(LayerObject *object) {
    s32 i;
    Vtx *v;

    object->unk100 += object->unk108[LAYER_DALPHA];
    if (object->unk100 >= 255.0f && (object->unk104 & 8)) {
        object->unk100 = 255.0f;
        object->unk104 &= ~8;
    }
    if (object->unk100 <= 0.0f && (object->unk104 & 4)) {
        object->node.unk18 = 0x80;
        object->unk100 = 0.0f;
        object->unk104 &= ~4;
    }
    if (object->unk100 >= 0.0f && object->unk100 <= 255.0f) {
        v = object->node.vtx;
        for (i = 0; i < object->node.unk1B; i++, v++) {
            v->cn[3] = object->unk100;
        }
    }
}
#else
void func_801422D8_ovl5(Obj *arg0) {
    s32 i;
    Vtx *v;

    arg0->alpha += arg0->dAlpha;
    if (arg0->alpha >= 255.0f && (arg0->flags & 8)) {
        arg0->alpha = 255.0f;
        arg0->flags &= ~8;
    }
    if (arg0->alpha <= 0.0f && (arg0->flags & 4)) {
        arg0->unk20 = 0x80;
        arg0->alpha = 0.0f;
        arg0->flags &= ~4;
    }
    if (arg0->alpha >= 0.0f && arg0->alpha <= 255.0f) {
        v = arg0->vtx;
        for (i = 0; i < arg0->unk23; i++, v++) {
            v->cn[3] = arg0->alpha;
        }
    }
}
#endif
