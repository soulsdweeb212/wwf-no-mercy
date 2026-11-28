#include "common.h"

extern s32 D_8015920C;
void func_80118A20(void *, void *, s32, s32);

void func_80116328(void) {
    s32 a[4];
    int i;
    s32 v = -1;
    for (i = 3; i >= 0; i--) a[i] = v;
    func_80118A20(a, a, 0x1400, 1);
    D_8015920C = 1;
}
