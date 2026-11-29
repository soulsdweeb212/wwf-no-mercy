#include "common.h"

extern s8 *func_80007F94();
extern u8 D_80154A50;
extern u8 D_80154A54;

s8 *func_80112920_ovl3(s32 a0, s32 a1, u8 *arg2) {
    s8 *p = func_80007F94();
    if (arg2 != 0 && *arg2 != 0) {
        p = func_80007F94(func_80007F94(func_80007F94(p, &D_80154A50), arg2), &D_80154A54);
    }
    *p = 0;
    return p;
}
