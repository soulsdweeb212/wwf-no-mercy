#include "common.h"

extern void (*D_8008D2C0)(s32, u8);

u8 *func_8002A5A4(s32 *a, u8 *p) {
    u8 c = *p++;
    s32 len = *p++;
    if (len & 0x80) {
        len = ((len & 0x7F) << 8) | *p++;
    }
    if ((a[0] & 3) == 2) {
        if (D_8008D2C0 != 0) {
            D_8008D2C0(a[0x44 / 4], c);
        }
    }
    return p;
}
