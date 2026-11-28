#include "common.h"

typedef struct { u8 a; u8 b; u8 c; s8 d; } E;
extern s16 D_80070D00;
extern E D_80076568[];
void func_80005D34(s32, u8);
void func_80005D64(s32, u8);
void func_80005DA4(s32);
void func_8001749C(void);

void func_80018338(s16 arg0) {
    u32 i;
    u8 a;
    s32 b;
    E *e;
    if (arg0 != 0) {
        if (D_80070D00 != arg0) {
            func_80005DA4(1);
        }
    } else {
        e = D_80076568;
        for (i = 0; i < 4; i++) {
            a = D_80076568[i].a;
            b = a & 0x7F;
            if (b != 0) {
                if (D_80076568[i].d <= 0) {
                    if (a & 0x80) {
                        D_80076568[i].a = b;
                        D_80076568[i].d = D_80076568[i].c;
                        func_80005D64((s16)i, b);
                        e->a = D_80076568[i].a - 1;
                    } else {
                        D_80076568[i].a = a | 0x80;
                        D_80076568[i].d = D_80076568[i].b;
                        func_80005D34((s16)i, b);
                    }
                } else {
                    e->d = D_80076568[i].d - 1;
                }
            }
            e++;
        }
        func_8001749C();
    }
    D_80070D00 = arg0;
}
