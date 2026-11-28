#include "common.h"

extern void (*D_8008D2C0)(s32, u8);
extern s32 D_8008D4F0;
void func_8002B7E0(s32, s32, s32);
void func_80033B50(s32 *, s32, s32);

u8 *func_8002A5A4(s32 *a, u8 *p) {
    u8 c = *p++;
    u8 d = *p++;
    if (d & 0x80) {
        p++;
    }
    if ((a[0] & 3) == 2) {
        if (D_8008D2C0 != 0) {
            D_8008D2C0(a[0x44 / 4], c);
        }
    }
    return p;
}

void func_8002B740(s32 a, s32 b) {
    func_8002B7E0(a, 0, b);
    func_80033B50(&D_8008D4F0, a, b);
}
