#include "common.h"

typedef struct { s32 f10, f14, f18, f1c, f20, f24; u8 *f28; s32 f2c, f30, f34, f38, f3c, f40, f44, f48, f4c, f50, f54, f58, f5c, f60; void *f64; s32 pad[4]; } T;
extern s32 func_80000E30(s32, void *, s32, s32);
extern void func_80036CD0(s32, s32, s32);
extern void func_80036E00(s32, T *, s32);
extern s32 D_8008D320;
extern s32 D_8008D324;
extern void func_80040380();
extern void func_80040450();

void func_8002B3A0(s32 *arg0) {
    T t;
    s32 buf[8];
    s32 a3;
    t.f10 = 0;
    t.f64 = buf;
    t.f18 = 2;
    t.f60 = D_8008D324 + 0x30;
    t.f50 = arg0[0];
    a3 = arg0[1];
    t.f20 = 2;
    t.f28 = (u8 *)func_80040380;
    t.f2c = (s32)func_80040450 - (s32)func_80040380;
    t.f24 = 0;
    t.f54 = a3;
    t.f30 = arg0[2];
    t.f38 = arg0[3];
    t.f34 = 0x1000;
    t.f3c = 0x800;
    t.f40 = 0;
    t.f44 = 0;
    t.f48 = 0;
    t.f4c = 0;
    t.f58 = 0;
    t.f5c = 0;
    func_80036E00(func_80000E30(D_8008D320, arg0, 2, a3), &t, 1);
    func_80036CD0(D_8008D324 + 0x30, 0, 1);
}
