#include "common.h"

typedef struct { s32 p0; s32 p4; } S8C;
typedef struct { s32 a, b, size, d; } T;
s32 func_800007D4(s32);
void func_8000093C(s32);
void func_80003BD0(T *, s32);
void func_80003C94(T *, s32, s32);

void func_8000F944(S8C *arg0, s16 arg1, s16 arg2) {
    T t1, t2, t3;

    if (arg1 != 0) {
        func_80003BD0(&t1, (u16)arg1);
        if (arg0->p0 != 0) {
            if (t1.size > 0x808) {
                func_8000093C(arg0->p0);
                arg0->p0 = 0;
                if (t1.size < 0x808) {
                    t1.size = 0x808;
                }
                arg0->p0 = func_800007D4(t1.size);
            }
        } else {
            if (t1.size < 0x808) {
                t1.size = 0x808;
            }
            arg0->p0 = func_800007D4(t1.size);
        }
        func_80003C94(&t3, (u16)arg1, arg0->p0);
    }
    if (arg2 != 0) {
        func_80003BD0(&t2, (u16)arg2);
        if (arg0->p4 != 0) {
            if (t2.size > 0x20) {
                func_8000093C(arg0->p4);
                arg0->p4 = 0;
                if (t2.size < 0x20) {
                    t2.size = 0x20;
                }
                arg0->p4 = func_800007D4(t2.size);
            }
        } else {
            if (t2.size < 0x20) {
                t2.size = 0x20;
            }
            arg0->p4 = func_800007D4(t2.size);
        }
        func_80003C94(&t3, (u16)arg2, arg0->p4);
    }
}
