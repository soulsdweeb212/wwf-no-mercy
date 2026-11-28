#include "common.h"

s32 func_8002782C(s32);
extern s32 D_80043620;

s32 func_8000390C(void) {
    s32 r;
    if (func_8002782C(D_80043620) != 0) {
        r = 1;
    } else {
        r = 0;
        D_80043620 = r;
    }
    return r;
}
