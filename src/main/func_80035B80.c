#include "common.h"

f32 func_80034EF0(f32);
f32 func_80036460(f32);
void func_80038820(f32 *);
void func_80038880(f32 *, s32);

void func_80035B80(s32 dst, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale) {
    f32 mf[16];
    f32 *row;
    f32 *p;
    f32 cot;
    f32 half;
    s32 i, j;

    row = mf;
    func_80038820(row);
    half = fovy * (3.1415926 / 180.0);
    half = half / 2.0f;
    cot = func_80034EF0(half) / func_80036460(half);
    mf[15] = 0;
    mf[11] = -1.0f;
    mf[5] = cot;
    mf[10] = (near + far) / (near - far);
    mf[14] = (2.0f * near * far) / (near - far);
    mf[0] = cot / aspect;
    for (i = 0; i < 4; i++) {
        j = 0;
        p = row;
        for (; j < 4; j++) {
            *p *= scale;
            p++;
        }
        row += 4;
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
    func_80038880(mf, dst);
}
