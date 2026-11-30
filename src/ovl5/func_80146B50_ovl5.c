#include "common.h"

f32 func_80034EF0(f32);
f32 func_80036460(f32);
extern f32 D_8016D900;
extern f32 D_8016D904;
extern f32 D_8016D908;
extern f32 D_8016D90C;
extern f32 D_8016D910;
extern f32 D_8016D914;
extern f32 D_8016D948;
extern f32 D_8016D94C;

void func_80146B50_ovl5(f32 arg0, f32 arg1) {
    f32 temp_fs0;
    f32 temp_fs1;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv1;

    temp_fv0 = D_8016D948 - arg0;
    D_8016D948 = temp_fv0;
    if (temp_fv0 > 360.0f) {
        D_8016D948 = temp_fv0 - 360.0f;
    }
    if (D_8016D948 < 0.0f) {
        D_8016D948 += 360.0f;
    }
    temp_fv0_2 = D_8016D94C + arg1;
    D_8016D94C = temp_fv0_2;
    if (temp_fv0_2 < 800.0f) {
        D_8016D94C = 800.0f;
    }
    if (D_8016D94C > 2000.0f) {
        D_8016D94C = 2000.0f;
    }
    temp_fs0 = D_8016D94C * 0.17500001f;
    temp_fs1 = D_8016D94C * 0.26000002f;
    temp_fv0_3 = func_80036460(D_8016D948 * 0.017453294f) * temp_fs0;
    D_8016D910 = 180.0f;
    D_8016D90C = temp_fv0_3;
    D_8016D914 = func_80034EF0(D_8016D948 * 0.017453294f) * temp_fs0;
    temp_fv1 = D_8016D90C + (func_80036460((D_8016D948 + 90.0f) * 0.017453294f) * D_8016D94C);
    D_8016D904 = D_8016D910 + temp_fs1;
    D_8016D900 = temp_fv1;
    D_8016D908 = D_8016D914 + (func_80034EF0((D_8016D948 + 90.0f) * 0.017453294f) * D_8016D94C);
}