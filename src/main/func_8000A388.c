#include "common.h"

/* identical to func_8000A358 (matched), with its names changed by decompdecomp */
typedef struct { s32 a; s32 b; s32 pad[5]; } Ent;
extern Ent *D_80091C84;
extern char D_45830[], D_45860[];
s32 func_80009E88(s32, s32);
void func_8000A220(s32);
void func_8000093C(s32);

s32 func_8000A388(s32 arg0, u16 arg1) {
    s32 v = func_80009E88(arg0, arg1);
    if (v == 0) return 0;
    func_8000A220(v);
    return -1;
}

void func_8000A2F8(void) {
    Ent *e = D_80091C84;
    s32 i = 0;
    do {
        i++;
        func_8000093C(e->b);
        e->a = 0;
        e->b = 0;
        e++;
    } while (i < 0x80);
}

void func_8000A280(void) {
    Ent *e = D_80091C84;
    s32 i = 0;
    do {
        i++;
        if (e->a == -1) {
            func_8000093C(e->b);
            e->b = 0;
            e->a = 0;
        }
        e++;
    } while (i < 0x80);
}

void func_8000A3B8(u32 **arg0) {
    u32 *p = *arg0;
    u32 *p1 = p + 2, *p2 = p + 4, *p3 = p + 6, *p4 = p + 8, *p5 = p + 10, *p6 = p + 12;
    *arg0 = p + 14;
    p[0] = 0xDE000000; p[1] = (u32)D_45830;
    p1[0] = 0xFD100000; p1[1] = (u32)D_45860;
    p2[0] = 0xE8000000; p2[1] = 0;
    p3[0] = 0xF5000100; p3[1] = 0x07000000;
    p4[0] = 0xE6000000; p4[1] = 0;
    p5[0] = 0xF0000000; p5[1] = 0x0703C000;
    p6[0] = 0xE7000000; p6[1] = 0;
}
