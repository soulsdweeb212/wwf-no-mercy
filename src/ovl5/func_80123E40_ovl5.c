#include "common.h"

#ifdef TARGET_PC
/* PC: the definitions' types (groups C's and D's sections of port_decls.h declare the same): func_801390A8_ovl5's
 * picture and palette ids are s16, which it narrows itself on the N64; func_801409D4_ovl5's two values are
 * pointer-wide integers. */
void func_801390A8_ovl5(s32 layer, s32 n, s32 x, s32 y, s32 w, s32 h, s16 file, s16 palette, s32 parent, s32 brother,
                        s32 flags);
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern u32 D_8016D9D4;

void func_80123E40_ovl5(u8 arg0) {
    s32 y;

    if (arg0 != 0) {
        y = 0x78;
        if (D_8016D9D4 - 4 < 2) {
            y = 0x46;
        }
        func_801390A8_ovl5(1, 0x27, 0x104, y, 0x50, 0x50, 0x4A96, 0x4A95, -1, -1, 0x1001);
        func_801409D4_ovl5(1, 0x27, 8, 0xFF1E1E1E, 0, 0);
        func_801409D4_ovl5(1, 0x27, 0x10, 0xA, 0, 0);
        if (D_8016D9D4 - 4 < 2) {
            func_801390A8_ovl5(1, 0x2A, 0x104, y + 0x46, 0x50, 0x50, 0x4A96, 0x4A95, -1, -1, 0x1001);
            func_801409D4_ovl5(1, 0x2A, 8, 0xFF1E1E1E, 0, 0);
            func_801409D4_ovl5(1, 0x2A, 0x10, 0xA, 0, 0);
            func_801390A8_ovl5(1, 0x38, 0x104, y + 0x23, 0x18, 0x18, 0x4A9E, 0x4A9D, -1, -1, 0);
            func_801409D4_ovl5(1, 0x38, 0x10, 0xA, 0, 0);
        }
    } else {
        func_801409D4_ovl5(1, 0x27, 0xF, 5, 0, 0);
        if (D_8016D9D4 - 4 < 2) {
            func_801409D4_ovl5(1, 0x2A, 0xF, 5, 0, 0);
            func_801409D4_ovl5(1, 0x38, 0xF, 5, 0, 0);
        }
    }
}
