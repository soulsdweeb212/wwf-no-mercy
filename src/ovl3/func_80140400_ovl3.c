#include "common.h"

typedef struct {
    s32 v[11];
} Row;

extern Row D_8015B930[4];
s32 func_800173C0(s32);
void func_801401BC_ovl3(s32);

s32 func_80140400_ovl3(s32 arg0) {
    s32 n = arg0 >> 8;
    s32 flag = 0;
    s32 low = arg0 & 0xFF;
    s32 i;

    if (n >= 10) {
        return arg0;
    }
    if (n == 9) {
        for (n = 0; n < 10; n++) {
            func_801401BC_ovl3(n);
        }
        n = 10;
    } else {
        func_801401BC_ovl3(n);
        n++;
    }
    for (i = 0; i < 4; i++) {
        if (D_8015B930[i].v[10] > 3999999) {
            D_8015B930[i].v[10] = 4000000;
        }
    }
    if (flag) {
        func_800173C0(0x404);
    }
    return (n << 8) | low;
}
