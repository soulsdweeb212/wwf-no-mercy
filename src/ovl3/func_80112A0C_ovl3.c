#include "common.h"

u8 *func_80007F94(u8 *, u8 *);
extern u8 D_80148B8C[];

void func_80112A0C_ovl3(u8 *arg0, u8 *arg1) {
    u8 *p = func_80007F94(func_80007F94(arg0, D_80148B8C), arg1);

    *p = 0;
}
