#include "common.h"

void func_80004EE8(void);
extern s32 D_80090B94;
extern u8 D_800A9350;
extern u8 *D_800F6134;

void func_800E4540_ovl1(void) {
    if (D_80090B94 > 99999990) {
        D_80090B94 = 99999990;
    }
    D_800F6134[0x6B83] = D_800A9350;
    *(s32 *) (D_800F6134 + 0x6B84) = D_80090B94;
    func_80004EE8();
}
