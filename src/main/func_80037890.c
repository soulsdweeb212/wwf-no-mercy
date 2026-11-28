#include "common.h"

s32 __osDisableInt();
void __osRestoreInt(s32);
u32 osGetCount();
extern u32 D_80091C80;
extern u64 D_800A1120;

u64 func_80037890(void) {
    s32 s;
    u32 d;
    u64 t;
    u64 b;

    s = __osDisableInt();
    d = osGetCount() - D_80091C80;
    b = D_800A1120;
    __osRestoreInt(s);
    t = d;
    return b + t;
}
