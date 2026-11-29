#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0x80 - 0x18];
    u16 f80;
    u8 pad82[8];
    u16 f8A;
    u8 pad8C[0xAA - 0x8C];
    s16 fAA;
    u8 padAC[0xBE - 0xAC];
    s16 fBE;
    u8 padC0[0xEE - 0xC0];
    u8 fEE;
} T;

s32 func_8013FEF4(T *a) {
    s32 base;
    s32 v;
    s32 r;

    r = 0;
    if (a->f80 & 0x10) {
        base = 0x2FBC;
        if (a->f8A & 1) base = 0x2FD5;
    } else {
        base = 0x2F79;
        if (a->f8A & 1) base = 0x2F7E;
    }
    if (a->fEE & 4) {
        if (!(a->f80 & 0x10)) {
            base = (-(a->f8A & 1) & 0x2F87) | 0x2F86;
        }
    } else if (a->f14 == 0x4F) {
        v = a->fBE;
        r = a->fAA;
        if (v >= 30) {
            r = (-((a->f80 & 0x10) == 0) & 3) | 2;
        } else if (v >= 22) {
            r = 2;
        } else {
            if ((v >= 15) & (r >= 64)) {
                r = 1;
            } else if (r >= 128) {
                r = 0;
            } else if (r >= 64) {
                r = 1;
            } else {
                r = 2;
            }
        }
    }
    return base + r;
}
