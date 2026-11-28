#include "common.h"

extern s8 D_8006A228[][8];
extern s8 D_8006A248[][8];
void func_8002240C(s16, s32, s32, s32);

void func_80013E40(s16 a, s16 b) {
    if (D_8006A228[a][b] >= 0) {
        func_8002240C(a, 0, D_8006A248[a][b], D_8006A228[a][b]);
        D_8006A228[a][b] = -1;
    }
}
