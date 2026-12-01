#include "common.h"

extern u16 D_80104D08;
extern u16 D_80104D0A;
extern u16 D_80104D0C;
extern u16 D_80104D0E;

s32 func_80127428_ovl3(s32 arg0) {
    if (D_80104D08 == arg0) {
        return 4;
    }
    if (D_80104D0A == arg0) {
        return 5;
    }
    if (D_80104D0C == arg0) {
        return 6;
    }
    if (D_80104D0E == arg0) {
        return 7;
    }
    return -1;
}
