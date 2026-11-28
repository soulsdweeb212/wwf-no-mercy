#include "common.h"

s32 func_8000423C();
s32 func_800043D0();
s32 func_80004CE4();
void func_8002FED0();
void func_80036B60(void *, void *, s32);
extern u8 D_80043640;
extern s32 D_80062C20;
extern s32 D_80062C24;
extern s32 D_80062FC0;
extern s32 D_80062FC8;

s16 func_80004148(s16);
void bcopy(void *, s32, s16);
extern s32 D_80062DB0;

s16 func_800028B4(s32 *, s16, s16);
s32 func_80002BB4(s32);
void func_80002DE4(s32, s32, s32, s16);
extern s16 D_800619B4;
extern s32 *D_80061D40[];

s32 func_80004C28(s32 a, s32 b) {
    s32 r;
    if (D_80043640 != 0) {
        func_8002FED0();
        func_80036B60(&D_80062FC8, &D_80062FC0, 1);
        D_80043640 = 0;
    }
    D_80062C20 = a;
    D_80062C24 = b;
    r = func_800043D0();
    if (r != -1 || (r = func_80004CE4()) != -1) {
        func_8000423C();
    }
    return r;
}

s16 func_80004B7C(s16 a, s16 b, s16 c) {
    s16 r;
    s16 n = c;
    r = func_80004148(a);
    if (r != -1) {
        if (c >= 0x79) {
            n = 0x78;
        }
        if (n > 0) {
            bcopy(&D_80062DB0, D_80062C20 + b * 0x78, n);
        }
    }
    return r;
}

s16 func_80002FA4(s32 a, s16 b, s16 c) {
    s32 sp10;
    s32 t;
    s16 r;
    sp10 = func_80002BB4(c == 0);
    t = *D_80061D40[c];
    r = func_800028B4(&sp10, b, c);
    func_80002DE4(a, sp10, r >= D_800619B4, (s16)t);
    return r;
}
