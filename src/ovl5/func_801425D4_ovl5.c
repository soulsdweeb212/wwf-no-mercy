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

s32 func_80036110(void);

#ifdef TARGET_PC
/* PC: the object is a LayerObject (port_decls.h), its fields by name. */
void func_801425D4_ovl5(LayerObject *object) {
    s32 i;
    s32 j;
    u8 *texels;
    u8 lastColumn;
    u8 lastRow;

    object->scaleX += object->unk108[LAYER_DSCALEX];
    object->scaleY += object->unk108[LAYER_DSCALEY];
    object->y += object->unk108[LAYER_DY];
    object->unk108[LAYER_DY] += 0.1f;
    if (object->unk108[LAYER_DY] > 2.0f) {
        object->node.unk18 = 0x80;
        object->unk104 &= ~0x40;
    } else if (object->picture.tex != NULL) {
        texels = object->picture.tex;
        lastColumn = texels[0];
        lastRow = texels[1];
        texels += 8;
        for (j = 0; j <= lastRow; j++) {
            for (i = 0; i <= lastColumn >> 1; i++, texels++) {
                if (func_80036110() % 5 == 0) {
                    *texels &= 0xF;
                }
                if (func_80036110() % 5 == 0) {
                    *texels &= 0xF0;
                }
            }
        }
    }
}
#else
void func_801425D4_ovl5(Obj *arg0) {
    s32 i;
    s32 j;
    u8 *p;
    u8 w;
    u8 h;

    arg0->scaleX += arg0->dScaleX;
    arg0->scaleY += arg0->dScaleY;
    arg0->y += arg0->dy;
    arg0->dy += 0.1f;
    if (arg0->dy > 2.0f) {
        arg0->unk20 = 0x80;
        arg0->flags &= ~0x40;
    } else if (arg0->image.unk0 != NULL) {
        p = arg0->image.unk0;
        w = p[0];
        h = p[1];
        p += 8;
        for (j = 0; j <= h; j++) {
            for (i = 0; i <= w >> 1; i++, p++) {
                if (func_80036110() % 5 == 0) {
                    *p &= 0xF;
                }
                if (func_80036110() % 5 == 0) {
                    *p &= 0xF0;
                }
            }
        }
    }
}
#endif
