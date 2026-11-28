#include "common.h"

typedef struct { s32 a, b, c, d; } V;
extern void func_80003BD0(V *, u16);
extern void *func_800007D4(s32);
extern void func_8000062C(s32, void *, s32);
extern void func_80003D64(void *, s32);
extern void func_8000093C(void *);

V func_80003C94(u16 arg1, s32 arg2) {
    V v;
    void *p;
    func_80003BD0(&v, arg1);
    if (v.d > 0) {
        p = func_800007D4(v.d);
        if (p != 0) {
            func_8000062C(v.a, p, v.d);
            func_80003D64(p, arg2);
            func_8000093C(p);
        } else {
            v.a = 0; v.b = 0; v.c = 0; v.d = 0;
        }
    } else {
        func_8000062C(v.a, (void *)arg2, v.c);
    }
    return v;
}
