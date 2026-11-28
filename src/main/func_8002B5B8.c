#include "common.h"

typedef struct Vt { void (*f0)(struct Vt *); void (*f4)(); void (*f8)(void *); } Vt;
typedef struct Ent { s32 a; s32 b; } Ent;
typedef struct Msg { s32 a; s32 b; void *c; void *d; } Msg;
extern void func_8002AFE4(void);
extern s32 func_8002B924(u32);
extern s32 func_8002E4E0(s32, s32 *, s32, s32);
extern u32 func_80030710(void);
extern s32 func_80030720(void);
extern void func_80030850(s32, s32);
extern s32 func_80034AE0(s32);
extern Vt *D_8005314C;
extern Ent *D_80053150;
extern u8 D_80054D20[];
extern Ent *D_8008D4E4;
extern s32 D_8008D4E8;
extern u8 func_80040380[];

void func_8002B5B8(void) {
    Msg m;
    s32 sp20;
    s32 s0;
    u32 s1;
    u32 s2;
    Ent *e;
    s32 r;

    m.c = func_80040380 + 0xD0;
    m.d = D_80054D20;
    m.a = D_8008D4E8;
    s1 = 0;
    D_8005314C->f0(D_8005314C);
    while (1) {
        do {
            D_8005314C->f4();
            s0 = func_80030720();
            s2 = func_80030710() >> 2;
        } while (s0 & 0x80000000);
        func_8002AFE4();
        if (D_80053150 != NULL && sp20 != 0) {
            func_80030850(D_80053150->a, D_80053150->b << 2);
        }
        e = D_8008D4E4 + s1;
        e->b = func_8002B924(s2);
        r = func_8002E4E0(D_8008D4E8, &sp20, func_80034AE0(e->a), e->b);
        if (sp20 != 0) {
            m.b = ((r - D_8008D4E8) >> 3) << 3;
            D_8005314C->f8(&m);
            D_80053150 = e;
        }
        s1 = (s1 + 1) % 3;
    }
}
