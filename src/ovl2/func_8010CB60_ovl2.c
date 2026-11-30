#include "common.h"

u8 *func_80007F94(u8 *, u8 *);
extern u8 D_80125864[];

void func_8010CB60_ovl2(u8 *arg0, u8 *arg1) {
    u8 *p = func_80007F94(func_80007F94(arg0, D_80125864), arg1);

    *p = 0;
}
