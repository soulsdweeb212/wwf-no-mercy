#include "common.h"

typedef struct { s32 pad0[3]; s32 c; s32 pad1[4]; s32 p20; s32 p24; } S8C;
typedef struct { s32 a, b, size, d; } T;
s32 func_800007D4(s32);
void func_8000093C(s32);
void func_80003BD0(T *, s32);
void func_80003C94(T *, s32, s32);
void func_8000C674(s32, s32);
extern u16 D_80047EB0;

void func_8000C8CC(S8C *arg0, s16 arg1, s16 arg2) {
    T t1, t2, t3;

    if (arg1 != 0) {
        func_80003BD0(&t1, (u16)arg1);
        if (arg0->p20 != 0) {
            if (t1.size > arg0->c) {
                func_8000093C(arg0->p20);
                arg0->p20 = 0;
                if (t1.size < 0x808) {
                    t1.size = 0x808;
                }
                arg0->p20 = func_800007D4(t1.size);
                arg0->c = t1.size;
            }
        } else {
            if (t1.size < 0x808) {
                t1.size = 0x808;
            }
            arg0->p20 = func_800007D4(t1.size);
            arg0->c = t1.size;
        }
        func_80003C94(&t3, (u16)arg1, arg0->p20);
    }
    if (arg2 != 0) {
        func_80003BD0(&t2, (u16)arg2);
        if (arg0->p24 != 0) {
            if (t2.size > 0x20) {
                func_8000093C(arg0->p24);
                arg0->p24 = 0;
                if (t2.size < 0x20) {
                    t2.size = 0x20;
                }
                arg0->p24 = func_800007D4(t2.size);
            }
        } else {
            if (t2.size < 0x20) {
                t2.size = 0x20;
            }
            arg0->p24 = func_800007D4(t2.size);
        }
        func_80003C94(&t3, (u16)arg2, arg0->p24);
        if (D_80047EB0 == 1) {
            func_8000C674(arg0->p24, (u16)(t2.size / 2));
        }
    }
}
