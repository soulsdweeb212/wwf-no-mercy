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



