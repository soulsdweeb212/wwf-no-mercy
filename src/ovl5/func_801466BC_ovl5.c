#include "common.h"

extern s32 D_8016D8A4;
extern s32 D_8016D8A8;
extern void *D_8016D8CC;
extern s32 (*D_8016D8D0)(s32, s32, void *);
extern s32 D_8016D8D4;
extern s32 D_8016D8D8;
extern s32 D_8016D8E0;
extern u8 D_8016D8E9[];

s32 func_801409D4_ovl5();

void func_801466BC_ovl5(void) {
    s32 row = D_8016D8D4 - D_8016D8D8;
    s32 n = D_8016D8A4 - D_8016D8E0;
    f32 x, y;

    if (row < n + 1) {
        row += D_8016D8E0;
    } else {
        row -= n + 1;
    }
    func_801409D4_ovl5(2, row, 0x20, &x, &y, 0);
    x = D_8016D8A8;
    D_8016D8E9[row] = D_8016D8D0(row, D_8016D8D4, D_8016D8CC);
    func_801409D4_ovl5(2, row, 4, (s32)x, (s32)y, 1);
    func_801409D4_ovl5(2, row, 0x23, 1, D_8016D8E9[row], 1);
    func_801409D4_ovl5(2, row, 1, 0x8005, 0, 1);
}
