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
void func_80142A10_ovl5(LayerObject *object) {
    s32 i;
    Vtx *v;
    s16 c = func_80036460(object->unk108[LAYER_DANGLE]) * 127.5f + 127.5f;

    if (c < 0) {
        c = 0;
    } else if (c > 0xFF) {
        c = 0xFF;
    }
    v = object->node.vtx;
    for (i = 0; i < object->node.unk1B; i++, v++) {
        v->cn[0] = c / 2 + 0x20;
        v->cn[1] = c / 2 + 0x20;
        v->cn[2] = c;
    }
    object->unk108[LAYER_DANGLE] += 0.3141592741012573;
    if (object->unk108[LAYER_DANGLE] >= 6.2831855f) {
        object->unk108[LAYER_DANGLE] -= 6.2831855f;
    }
}
#else
void func_80142A10_ovl5(Obj *arg0) {
    s32 i;
    Vtx *v;
    s16 c = func_80036460(arg0->dAngle) * 127.5f + 127.5f;

    if (c < 0) {
        c = 0;
    } else if (c > 0xFF) {
        c = 0xFF;
    }
    v = arg0->vtx;
    for (i = 0; i < arg0->unk23; i++, v++) {
        v->cn[0] = c / 2 + 0x20;
        v->cn[1] = c / 2 + 0x20;
        v->cn[2] = c;
    }
    arg0->dAngle += 0.3141592741012573;
    if (arg0->dAngle >= 6.2831855f) {
        arg0->dAngle -= 6.2831855f;
    }
}
#endif
