#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010783C_ovl5 */
s32 func_8010783C_ovl5(s32);
#endif
s32 func_80138EF8_ovl5();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern s32 D_801504E0;

void func_8011A878_ovl5(void) {
    if (func_80138EF8_ovl5() & 0xFF) {
        func_8010783C_ovl5(0);
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 0, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0x64, 0);
        func_801409D4_ovl5(0, 8, 0, 0, -0x64, 1);
        func_801409D4_ovl5(0, 0x37, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 0x38, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 4, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 5, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 6, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 7, 0, 0, -0x64, 0);
        D_801504E0 = 5;
    }
}
