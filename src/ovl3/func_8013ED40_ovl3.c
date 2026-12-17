#include "common.h"

s32 bcopy(s32 *, s32, s32);
s32 func_8000A388(s32, s32);
s32 func_8013DC74_ovl3(s32);
s32 func_8013DDB8_ovl3(s32);
extern s32 D_8010555A;
extern s32 D_801581FC;
extern s32 D_801582A8;

void func_8013ED40_ovl3(s32 arg0) {
    s32 len;
    s32 name;

    D_801581FC = 1;
    len = func_8013DDB8_ovl3(D_801582A8);
    name = func_8013DC74_ovl3(arg0);
    func_8000A388(name, 0x30);
    bcopy(&D_8010555A, name, len + 1);
}
