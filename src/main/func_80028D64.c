#include "common.h"

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x94 - 0x10];
    s32 f94;
    u8 pad98[0xBD - 0x98];
    u8 fBD;
    u8 padBE[0xD4 - 0xBE];
    u8 fD4;
    u8 padD5[0xD9 - 0xD5];
    u8 fD9;
    u8 fDA;
} O;

void func_80028D64(O *a) {
    u32 x;
    do {
        x = a->fD9 + a->fD4;
        a->f94 += 0x100;
        if (x < 0x40) {
            a->fD9 = x;
        } else {
            a->fD9 = x & 0x3F;
            x >>= 6;
            if (a->fDA == 0) {
                a->fBD += x;
                if (a->fBD >= 0x80) {
                    a->fBD = 0x7F;
                    a->fDA = 1;
                }
            } else {
                a->fBD -= x;
                if (a->fBD >= 0x80 || a->fBD == 0) {
                    a->fBD = 0;
                    a->fDA = 0;
                }
            }
        }
    } while (a->f94 - a->fC < 0);
}
