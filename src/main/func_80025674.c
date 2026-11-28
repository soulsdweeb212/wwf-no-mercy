#include "common.h"

extern f32 D_80089030;
extern s16 D_80089034;
extern s8 D_80089036;
extern s8 D_80089037;

void func_80025674(s32 a, s8 b) {
    D_80089037 = 1;
    D_80089034 = a & 0xFF;
    D_80089036 = b;
    if (D_80089030 > 9.5f) {
        D_80089030 = 9.5f;
    } else if (D_80089030 < 0.0f) {
        D_80089030 = 0.0f;
    }
}
