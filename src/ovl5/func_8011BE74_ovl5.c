#include "common.h"

extern s16 D_80147950[];
u8 *func_801084CC_ovl5(s32);

static inline void copystr(u8 *dst, u8 *src) {
    bcopy(src, dst, func_8003D7C0(src) + 1);
}

void func_8011BE74_ovl5(s32 arg0, s32 arg1, u8 *arg2) {
    u8 *p = func_801084CC_ovl5(D_80147950[arg0]) + 8;
    s32 count = *p;
    s32 i;
    s32 j;
    s32 n;
    u8 *name;
    u8 id;
    u8 a;
    u8 b;

    p += 2;
    for (i = 0; i < count; i++) {
        while (*p++ != 0) {
        }
        n = *p;
        p += 3;
        for (j = 0; j < n; j++) {
            id = *p++;
            name = p;
            while (*p != 0) {
                p++;
            }
            p++;
            a = *p++;
            b = *p++;
            if (id == arg1) {
                arg2[0] = i;
                arg2[1] = a;
                arg2[2] = b;
                copystr(arg2 + 3, name);
                return;
            }
        }
    }
    arg2[0] = -1;
    arg2[1] = 0;
    name = "ERROR";
    copystr(arg2 + 2, name);
}
