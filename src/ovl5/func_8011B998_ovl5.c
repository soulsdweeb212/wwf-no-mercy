#include "common.h"

extern s16 D_80147950[];
extern u8 D_8014C708[];   /* "Error" */
#ifdef TARGET_PC
/* PC: the N64 C calls func_80036AD0 without declaring it; this is its definition's type. port_decls.h declares
 * func_801084CC_ovl5. */
s32 func_80036AD0(u8 *buf, u8 *fmt, ...);
#else
u8 *func_801084CC_ovl5(s32);
#endif

u8 *func_8011B998_ovl5(s32 arg0, s32 arg1, u8 *arg2) {
#ifdef TARGET_PC
    /* PC: func_801084CC_ovl5 returns its Ovl5Resource, whose data starts at +8 on the N64. */
    u8 *p = func_801084CC_ovl5(D_80147950[arg0])->data;
#else
    u8 *p = func_801084CC_ovl5(D_80147950[arg0]) + 8;
#endif
    s32 count = *p++;
    s32 def = *p++;
    s32 i;
    s32 j;
    s32 n;
    u8 x;
    u8 y;
    s32 a;
    s32 b;

    if (arg1 == -1) {
        *arg2 = count;
        return arg2;
    }
    if (arg1 == -2) {
        *arg2 = def;
        return arg2;
    }
    if (arg1 == -3 || arg1 == -4) {
        a = 0;
        b = 0;
        for (i = 0; i < count; i++) {
            while (*p++ != 0) {
            }
            n = *p++;
            x = *p++;
            y = *p++;
            a += x != 0;
            b += y != 0;
            for (j = 0; j < n; j++) {
                while (*++p != 0) {
                }
                p += 3;
            }
        }
        if (arg1 == -3) {
            *arg2 = a;
        }
        if (arg1 == -4) {
            *arg2 = b;
        }
        return arg2;
    }
    if (arg1 >= count) {
        func_80036AD0(arg2, D_8014C708);
    } else {
        while (arg1 != 0) {
            while (*p++ != 0) {
            }
            n = *p;
            p += 3;
            for (i = 0; i < n; i++) {
                while (*++p != 0) {
                }
                p += 3;
            }
            arg1--;
        }
        func_80036AD0(arg2, p);
    }
    return arg2;
}
