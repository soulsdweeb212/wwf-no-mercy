#include "common.h"

#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_80125270_ovl5(void) {
    s32 i;

    func_801409D4_ovl5(1, 4, 0xF, 5, 0, 3);
    i = 0;
    do {
        func_801409D4_ovl5(1, i + 0x10, 0x12, 5, 0, 0);
        i += 1;
    } while (i < 6);
    func_801409D4_ovl5(1, 0x16, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0, 0xF, 5, 0, 3);
}
