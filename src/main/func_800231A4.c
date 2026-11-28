#include "common.h"

extern s32 D_80084620[];
extern u8 D_8005288C[];
extern u8 D_800528BC[];
s16 func_8000214C(void *, void *);

void func_800231A4(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if (func_8000214C(D_800528BC + i * 12, D_8005288C + i * 12) != 0)
            D_80084620[i] = 5;
        else
            D_80084620[i] = 0;
    }
}
