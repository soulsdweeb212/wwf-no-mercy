/* func_80001E08: multiplies two 4x4 float matrices. Suggested name: mtxMulF(a, b, out).
 *
 *     for i, j in 0..3: out[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + a[i][3] * b[3][j];
 *
 * It is the product libultra's guMtxCatF computes (a x b for matrices that act on row vectors: first a, then b), but it
 * writes straight into out, without a temporary matrix. Each row of a is loaded before that row of out is written, so
 * out may be a itself, but not b. 33 functions call it: 8 in main (func_80001580 for the camera matrix D_80062BA8,
 * func_800022D8, func_8000E1D8, func_80012130, ...), 3 in overlay 4 and 22 in overlay 5. */
#include "common.h"

#define COL(i, j) \
    s = x0 * b[0][j]; s += x1 * b[1][j]; s += x2 * b[2][j]; s += x3 * b[3][j]; c[i][j] = s;
#define ROW(i) \
    x0 = a[i][0]; x1 = a[i][1]; x2 = a[i][2]; x3 = a[i][3]; \
    COL(i, 0) COL(i, 1) COL(i, 2) COL(i, 3)
#ifdef TARGET_PC
/* PC: port_decls.h declares the matrices void *, because the callers have several types for them. */
void func_80001E08(void *aIn, void *bIn, void *out) {
    f32 (*a)[4] = aIn;
    f32 (*b)[4] = bIn;
    f32 (*c)[4] = out;
#else
void func_80001E08(f32 a[4][4], f32 b[4][4], f32 c[4][4]) {
#endif
    f32 x0, x1, x2, x3, s;
    ROW(0)
    ROW(1)
    ROW(2)
    ROW(3)
}
