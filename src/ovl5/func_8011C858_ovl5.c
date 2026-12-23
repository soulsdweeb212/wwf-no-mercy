#include "common.h"

#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5();
#endif

void func_8011C858_ovl5(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    f32 x;
    f32 y;
    f32 left;
    s32 n = (arg0 == 4 || arg0 == 7) ? 8 : 12;

    if (arg1 >= 0 && (arg3 & 1)) {
        left = -(f32)(n - 1) * 4.0f;
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
         * port_decls.h), so the addresses pass whole. */
        func_801409D4_ovl5(1, 0x1C, 0x20, (intptr_t)&x, (intptr_t)&y, 0);
#else
        func_801409D4_ovl5(1, 0x1C, 0x20, &x, &y, 0);
#endif
        x += arg1 * 8 + left;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(1, 0x1E, 3, (intptr_t)&x, (intptr_t)&y, 0);
#else
        func_801409D4_ovl5(1, 0x1E, 3, &x, &y, 0);
#endif
        if (func_801409D4_ovl5(1, 0x1E, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(1, 0x1E, 0x11, 10, 0, 0);
            func_801409D4_ovl5(1, 0x1E, 0, 5, -1000, 0);
        } else {
            func_801409D4_ovl5(1, 0x1E, 0x10, 10, 0, 0);
            func_801409D4_ovl5(1, 0x1E, 0, 5, -1000, 0);
            func_801409D4_ovl5(1, 0x1E, 0x1F, 5, 0, 1);
        }
    } else {
        func_801409D4_ovl5(1, 0x1E, 0, 0x80, 0, 0);
    }
    if (arg2 >= 0 && (arg3 & 2)) {
        left = -(f32)(n - 1) * 4.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(1, 0x1D, 0x20, (intptr_t)&x, (intptr_t)&y, 0);
#else
        func_801409D4_ovl5(1, 0x1D, 0x20, &x, &y, 0);
#endif
        x += arg2 * 8 + left;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(1, 0x1F, 3, (intptr_t)&x, (intptr_t)&y, 0);
#else
        func_801409D4_ovl5(1, 0x1F, 3, &x, &y, 0);
#endif
        if (func_801409D4_ovl5(1, 0x1F, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(1, 0x1F, 0x11, 10, 0, 0);
            func_801409D4_ovl5(1, 0x1F, 0, 5, -1000, 0);
        } else {
            func_801409D4_ovl5(1, 0x1F, 0x10, 10, 0, 0);
            func_801409D4_ovl5(1, 0x1F, 0, 5, -1000, 0);
            func_801409D4_ovl5(1, 0x1F, 0x1F, 5, 0, 1);
        }
    } else {
        func_801409D4_ovl5(1, 0x1F, 0, 0x80, 0, 0);
    }
}
