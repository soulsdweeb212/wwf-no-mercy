#include "common.h"

extern char D_80045964[];
s32 func_80007F34(u8 *);

char *func_80007F80(s32 a) {
    return &D_80045964[a & 0xF];
}

s32 func_80007F34(u8 *p) {
    switch (*p & 0xF0) {
    case 0x80:
    case 0x90:
    case 0xE0:
    case 0xF0:
        return 2;
    }
    return 1;
}

u8 *func_80007FF8(u8 *p) {
    while (*p != 0) {
        if (*p == 0xA) {
            p++;
            break;
        }
        p += func_80007F34(p);
    }
    return p;
}

s32 func_8000805C(u8 *p) {
    s32 n = 1;
    while (*p != 0) {
        n += (*p == 0xA);
        p += func_80007F34(p);
    }
    return n;
}
