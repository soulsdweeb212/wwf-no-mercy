#include "common.h"

void func_80017C64(s32, s32, s32);
extern s16 D_80133C88;

void func_8010E604_ovl2(void) {
    if (D_80133C88 >= 0) {
        if (D_80133C88 == 0) {
            func_80017C64(0, 0, 0);
        } else {
            func_80017C64(D_80133C88, 0x20, 0x50);
        }
    }
}
