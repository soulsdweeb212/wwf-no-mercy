#include "common.h"

#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5();
#endif

void func_80123074_ovl5(s32 arg0, u8 arg1, u8 arg2, s32 arg3) {
    f32 scale;
    s32 x;
    s32 y;
    s32 obj = 0x15;
    s32 back;

    if (arg1 != 0) {
        obj = 3;
    }
    back = (arg1 != 0) ? 0xC : 0x1E;
    if (arg2 != 0) {
        obj += arg0;
        scale = 1.25f;
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
         * port_decls.h), so the addresses pass whole. */
        func_801409D4_ovl5(1, obj, 6, (intptr_t)&scale, (intptr_t)&scale, 0);
#else
        func_801409D4_ovl5(1, obj, 6, &scale, &scale, 0);
#endif
        func_801409D4_ovl5(1, obj, 8, -1, 0, 0);
        func_801409D4_ovl5(1, obj, 0xA, -0x64, 0, 0);
        func_801409D4_ovl5(1, back + arg0, 0, 0x80, 0, 0);
        x = (arg0 % 3 - 1) * 29 + 0x58;
        y = (arg0 / 3 - 1) * 29 + 0x80;
        func_801409D4_ovl5(1, 0x37, 0x13, 3, 0, 1);
        func_801409D4_ovl5(1, 0x37, 0xA, -0x12C, 0, 0);
        func_801409D4_ovl5(1, 0x36, 0xA, -0xC8, 0, 0);
        func_801409D4_ovl5(1, 0x37, 2, x, y, 1);
        scale = 1.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(1, 0x37, 6, (intptr_t)&scale, (intptr_t)&scale, 1);
#else
        func_801409D4_ovl5(1, 0x37, 6, &scale, &scale, 1);
#endif
        if ((arg3 & 0x7FFF) > 0xA00) {
            func_801409D4_ovl5(1, 0x36, 8, 0xFFFF2060, 0, 0);
        } else {
            func_801409D4_ovl5(1, 0x36, 8, 0xFF91FF20, 0, 0);
        }
    } else {
        obj += arg0;
        scale = 1.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(1, obj, 6, (intptr_t)&scale, (intptr_t)&scale, 0);
#else
        func_801409D4_ovl5(1, obj, 6, &scale, &scale, 0);
#endif
        func_801409D4_ovl5(1, obj, 8, 0xFFAFAFAF, 0, 0);
        func_801409D4_ovl5(1, obj, 0xA, 0xC8, 0, 0);
        func_801409D4_ovl5(1, back + arg0, 0, 0x8005, 0x64, 0);
    }
}
