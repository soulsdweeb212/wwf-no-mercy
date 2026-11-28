#include "common.h"

#define COL(i, j) \
    s = x0 * b[0][j]; s += x1 * b[1][j]; s += x2 * b[2][j]; s += x3 * b[3][j]; c[i][j] = s;
#define ROW(i) \
    x0 = a[i][0]; x1 = a[i][1]; x2 = a[i][2]; x3 = a[i][3]; \
    COL(i, 0) COL(i, 1) COL(i, 2) COL(i, 3)
void func_80001E08(f32 a[4][4], f32 b[4][4], f32 c[4][4]) {
    f32 x0, x1, x2, x3, s;
    ROW(0)
    ROW(1)
    ROW(2)
    ROW(3)
}
