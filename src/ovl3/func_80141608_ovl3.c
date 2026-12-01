#include "common.h"

extern u16 D_80104D08[4];

void func_80141608_ovl3(s32 arg0, s32 arg1) {
    s32 i;
    s32 n; /* not set when no button is down */
    s32 old = -1;
    u16 value;

    for (i = 0; i < 4; i++) {
        if (D_80104D08[i] == arg1) {
            old = i;
        }
    }
    if (arg0 & 8) {
        n = 0;
    } else if (arg0 & 4) {
        n = 1;
    } else if (arg0 & 2) {
        n = 2;
    } else if (arg0 & 1) {
        n = 3;
    }
    value = D_80104D08[n];
    D_80104D08[n] = arg1;
    if (old >= 0) {
        D_80104D08[old] = value;
    }
}
