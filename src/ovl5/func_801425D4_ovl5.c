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

f32 func_80036460(f32);
f32 func_80034EF0(f32);

s32 func_80036110(void);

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
