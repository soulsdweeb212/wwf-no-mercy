#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 w;
} Vec;

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    u8 pad264[0xB4];
} Obj;

void func_8011E5D8_ovl2(s32);
extern Obj *D_80106128;
extern s32 D_80106450[];
extern Vec D_8015C850[];

void func_8011E888_ovl2(s32 arg0) {
    Obj *p = &D_80106128[arg0];
    Vec *v = &D_8015C850[arg0];

    if (D_80106450[arg0] == 0) {
        p->unk254 = v->x;
        p->unk258 = v->y;
        p->unk25C = v->z;
        p->unk260 = v->w;
        D_80106450[arg0] = 1;
    } else {
        func_8011E5D8_ovl2(arg0);
    }
}
