#include "common.h"

#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern s32 D_80150674;

void func_801260FC_ovl5(void) {
    s32 i;

    for (i = 0; i < D_80150674; i++) {
        func_801409D4_ovl5(1, i + 1, 0xF, 5, 0, 0);
    }
    func_801409D4_ovl5(1, 0xA, 0xF, 5, 0, 0);
}
