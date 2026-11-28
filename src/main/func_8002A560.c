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

u8 *func_8002A5A4(s32 *a, u8 *p) {
    u8 c = *p++;
    if (*p++ & 0x80) {
        p++;
    }
    if ((a[0] & 3) == 2) {
        if (D_8008D2C0 != 0) {
            D_8008D2C0(a[0x44 / 4]);
        }
    }
    return p;
}

void func_8002B740(s32 a, s32 b) {
    func_8002B7E0(0, b);
    func_80033B50(&D_8008D4F0, a, b);
}

void func_8002B80C(u8 *d, u8 *s, s32 n) {
    if (s < d) {
        d += n;
        s += n;
        n--;
        while (n != -1) {
            *--d = *--s;
            n--;
        }
    } else {
        n--;
        while (n != -1) {
            *d++ = *s++;
            n--;
        }
    }
}
