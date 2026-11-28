#include "common.h"

extern int func_80001A78(int, u8 *);
extern s16 D_80047EB2;
extern void func_8000E1D8(int, int, int, int, f32, f32, f32, f32, int);

void func_8000E6D0(u8 a, u8 b, u8 c, u8 d) {
    u8 buf[4];
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[3] = d;
    func_80001A78(0, buf);
    D_80047EB2 = 1;
}

void func_8000E70C(void) {
    u8 buf[4];
    u8 i;
    buf[0] = 0x80;
    buf[1] = 0x80;
    buf[2] = 0x80;
    buf[3] = 0xFF;
    for (i = 0; i < 4; i++) {
        func_80001A78(i, buf);
    }
    D_80047EB2 = 0;
}

void func_8000E4F8(int a, int b, int c, int d, f32 w, f32 x, f32 y, f32 z, u16 e) {
    func_8000E1D8(a, b, c, d, w, x, y, z, e);
}

void func_8000E4BC(int a, int b, int c, int d, f32 w, f32 x, f32 y, f32 z) {
    func_8000E1D8(a, b, c, d, w, x, y, z, 0);
}
