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
void func_80142BE8_ovl5(LayerObject *object) {
    s32 i;
    u16 *pal;
    u16 c;

    if (object->unk108[LAYER_DANGLE] < 2.0f) {
        object->unk108[LAYER_DANGLE] += 1.0f;
        return;
    }
    pal = object->picture.pal;
    c = pal[14];
    for (i = 14; i >= 3; i--) {
        pal[i] = pal[i - 1];
    }
    pal[2] = c;
}
#else
void func_80142BE8_ovl5(Obj *arg0) {
    s32 i;
    u16 *pal;
    u16 c;

    if (arg0->dAngle < 2.0f) {
        arg0->dAngle += 1.0f;
        return;
    }
    pal = arg0->image.unk4;
    c = pal[14];
    for (i = 14; i >= 3; i--) {
        pal[i] = pal[i - 1];
    }
    pal[2] = c;
}
#endif
