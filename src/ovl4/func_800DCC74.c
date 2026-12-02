#include "common.h"

extern s32 D_80158E90;
extern s16 D_80158E94;

void func_800DCC74(s32 arg0) {
    if (D_80158E90 == 0) {
        D_80158E90 = arg0;
        D_80158E94 = 0;
    }
}
