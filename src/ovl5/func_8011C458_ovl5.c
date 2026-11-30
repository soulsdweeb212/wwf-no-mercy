#include "common.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct { s8 pad0[0xC]; Vec pos; } Obj;
typedef struct { s8 pad0[0x14]; Obj *obj; s8 pad18[0x44]; f32 mtx[4][4]; s8 pad9C[0x40]; } Wrestler;
typedef struct { Vec pos; s8 padC[0x70]; } Item;

void bcopy(void *, void *, s32);
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_8000E670(f32 *, f32 *, f32 *);
void func_8000E698(f32 *, f32 *, f32 *);
f32 func_80034EF0(f32);
void func_80035040(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 func_80036460(f32);
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
extern Wrestler D_80091CC0[];
extern Item D_800A1190[];

void func_8011C458_ovl5(s32 arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    Vec v;
    Vec pos;
    Vec rot;
    f32 m1[4][4];
    f32 m2[4][4];
    f32 a;
    f32 w;

    if (arg1 != 0) {
        bcopy(&D_800A1190[arg0].pos, &v, sizeof(Vec));
    } else {
        bcopy(&D_80091CC0[arg0].obj->pos, &v, sizeof(Vec));
    }
    func_8000E670(&pos.x, &pos.y, &pos.z);
    func_8000E698(&rot.x, &rot.y, &rot.z);
    func_80035040(m1, pos.x, pos.y, pos.z, rot.x, rot.y, rot.z, 0.0f, 1.0f, 0.0f);
    func_80001E08(D_80091CC0[arg0].mtx, m1, m2);
    func_80038B20(m2, v.x, v.y, v.z, &v.x, &v.y, &v.z);
    a = (3.1415926 / 180) * 16.5;
    w = -v.z * func_80036460(a) / func_80034EF0(a);
    *arg2 = v.x * 160.0f / w;
    *arg3 = v.y * 120.0f / w;
    *arg2 = *arg2 + 160.0f;
    *arg3 = 120.0f - *arg3;
}
