#include "common.h"

void func_80011EE0(void);
void func_80014678(s16);
void func_8001B39C(void);
void func_80024AE4(void);
void func_800E5D50_ovl1(void);
extern u8 D_80097FD8;

void func_800DA388_ovl1(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_80014678(i);
    }
    func_80024AE4();
    func_80011EE0();
    if (D_80097FD8 != 0) {
        func_8001B39C();
    }
    func_800E5D50_ovl1();
}
