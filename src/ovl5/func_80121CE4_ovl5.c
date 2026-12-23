#include "common.h"

void func_8013A690_ovl5(s32, s32, s32, s32);
#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_80121CE4_ovl5(u8 arg0) {
    if (arg0 != 0) {
        func_8013A690_ovl5(0, 0, 0x4A72, 0x4A71);
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 0, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0x64, 0);
    } else {
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 0, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0x64, 0);
        func_801409D4_ovl5(0, 8, 0, 0, -0x64, 1);
        func_801409D4_ovl5(0, 0x37, 0, 0x8000, -0xC8, 0);
        func_801409D4_ovl5(0, 0x38, 0, 0x8000, -0xC8, 0);
        func_801409D4_ovl5(0, 4, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 5, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 6, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 7, 0, 0x8000, -0x64, 0);
    }
}
