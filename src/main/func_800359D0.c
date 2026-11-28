#include "common.h"

f32 func_80034EF0(f32);
f32 func_80036460(f32);
void func_80038820(f32 (*)[4]);

void func_800359D0(f32 mf[4][4], u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale) {
    f32 half;
    f32 cot;
    s32 i, j;

    func_80038820(mf);
    fovy = fovy * (3.1415926 / 180.0);
    half = fovy / 2.0f;
    cot = func_80034EF0(half) / func_80036460(half);
    mf[3][3] = 0;
    mf[2][3] = -1.0f;
    mf[1][1] = cot;
    mf[2][2] = (near + far) / (near - far);
    mf[3][2] = (2.0f * near * far) / (near - far);
    mf[0][0] = cot / aspect;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mf[i][j] *= scale;
        }
    }
    if (perspNorm != NULL) {
        if (near + far <= 2.0) {
            *perspNorm = 0xFFFF;
        } else {
            *perspNorm = 131072.0 / (near + far);
            if (*perspNorm == 0) {
                *perspNorm = 1;
            }
        }
    }
}
