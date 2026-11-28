#include "common.h"

extern s32 D_8008D2B0;
extern void (*D_8008D2C0)(s32);
extern s32 D_8008D4F0;
void func_8002AE10(u8);
void func_8002B7E0(s32, s32);
void func_80033B50(s32 *, s32, s32);

u8 *func_8002A560(s32 a, u8 *p) {
    u8 c = *p++;
    if (D_8008D2B0 == 1) {
        func_8002AE10(c);
    }
    return p;
}



