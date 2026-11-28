#include "common.h"

typedef struct { s32 a; s32 b; } P36;
extern P36 D_800A9848[];
extern s32 D_800537A0;
extern s32 D_80054AFC;
s32 __osDisableInt();
void __osRestoreInt(s32);
void func_80036E00(s32, s32, s32);

void func_80036F30(s32 arg0, s32 arg1, s32 arg2) {
    s32 s;
    P36 *p;

    s = __osDisableInt();
    p = &D_800A9848[arg0];
    p->a = arg1;
    p->b = arg2;
    if (arg0 == 0xE) {
        if (D_80054AFC != 0 && D_800537A0 == 0) {
            func_80036E00(arg1, arg2, 0);
        }
        D_800537A0 = 1;
    }
    __osRestoreInt(s);
}
