#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
void func_80029470();
extern s32 D_8008D2A0;
f32 func_80036460(f32);

void func_80029774(s32 *p, s32 add, s32 n) {
    s32 i;
    for (i = 0; i < n; ) {
        i++;
        if (*p != 0) {
            *p += add;
        }
        p++;
    }
}



