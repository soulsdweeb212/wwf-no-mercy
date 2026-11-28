#include "common.h"

void func_80038820(void *);
f32 func_80034EF0(f32); f32 func_80036460(f32);
void func_80038A60(f32 *, f32 *, f32 *);
extern f32 D_80053760;

void func_80034B50(f32 mf[4][4], f32 a, f32 x, f32 y, f32 z)
{
    f32 s, c, h, invh;

    func_80038A60(&x, &y, &z);

    a *= D_80053760;
    s = func_80036460(a);
    c = func_80034EF0(a);

    h = __builtin_sqrtf(x * x + z * z);

    func_80038820(mf);

    if (h != 0.0f) {
        invh = 1.0f / h;

        mf[0][0] = (-z * c - s * y * x) * invh;
        mf[1][0] = (z * s - c * y * x) * invh;
        mf[3][0] = 0.0f;
        mf[2][0] = -x;

        mf[0][1] = s * h;
        mf[1][1] = c * h;
        mf[3][1] = 0.0f;
        mf[2][1] = -y;

        mf[0][2] = (c * x - s * y * z) * invh;
        mf[2][2] = -z;
        mf[3][2] = 0.0f;
        mf[1][2] = (-s * x - c * y * z) * invh;

        mf[0][3] = 0.0f;
        mf[1][3] = 0.0f;
        mf[2][3] = 0.0f;
        mf[3][3] = 1.0f;
    }
}
