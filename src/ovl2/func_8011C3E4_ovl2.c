#include "common.h"

void func_8011C274_ovl2(s32 *, s32, s32 *);
extern s32 D_801318E0[];
extern s32 D_80131940[];

void func_8011C3E4_ovl2(s32 *arg0, s32 arg1) {
    s32 g = *arg0;

    if (arg1 >= 0x13) {
        func_8011C274_ovl2(&g, arg1 - 0x13, D_80131940);
    } else {
        func_8011C274_ovl2(&g, arg1, D_801318E0);
    }
    *arg0 = g;
}
