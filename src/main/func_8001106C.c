#include "common.h"

void func_80038820(void *);
f32 func_80034EF0(f32);
f32 func_80036460(f32);
extern f32 D_80047EC0;
extern f64 D_80055B90;

void func_8001106C(f32 mf[4][4], f32 fovy, f32 aspect, f32 near, f32 far) {
    f32 cot;
    f32 sn;
    f32 t;

    func_80038820(mf);
    fovy *= D_80047EC0;
    fovy *= 0.5f;
    sn = func_80036460(fovy);
    cot = sn / func_80034EF0(fovy);
    t = D_80055B90 / (2.0 * near * far);
    mf[2][2] = 0;
    mf[3][2] = -1.0f;
    mf[1][1] = cot;
    mf[0][0] = cot * aspect;
    mf[2][3] = (near - far) * t;
    mf[3][3] = (near + far) * t;
}
