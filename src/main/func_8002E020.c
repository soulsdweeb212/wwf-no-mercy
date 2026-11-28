#include "common.h"

typedef struct Msg { struct Msg *next; s32 f4; s16 f8; u16 fA; s32 fC; s32 f10; } Msg;
typedef struct Gl { char pad[0x1C]; s32 f1C; } Gl;
typedef struct Obj { char pad[8]; char *p8; } Obj;
extern Gl *D_80053414;
extern Msg *func_8002E648();
extern void func_8002C4E8();
extern u8 D_80053480;
extern s32 D_A4500000;
extern s32 func_8003D760();
extern s32 func_80034AE0(s32);

void func_8002DF90(Obj *o, s32 a) {
    Msg *m;
    s32 t;
    if (o->p8 != 0) {
        m = func_8002E648();
        if (m != 0) {
            t = D_80053414->f1C + *(s32 *)(o->p8 + 0x88);
            m->f8 = 0xC;
            m->fC = a & 0xFF;
            m->next = 0;
            m->f4 = t;
            func_8002C4E8(o->p8, 3, m);
        }
    }
}

void func_8002E020(Obj *o, f32 a) {
    Msg *m;
    s32 t;
    if (o->p8 != 0) {
        m = func_8002E648();
        if (m != 0) {
            t = D_80053414->f1C + *(s32 *)(o->p8 + 0x88);
            m->f8 = 7;
            *(f32 *)&m->fC = a;
            m->next = 0;
            m->f4 = t;
            func_8002C4E8(o->p8, 3, m);
        }
    }
}

s32 func_80030850(s32 a, s32 b) {
    s32 r = -1;
    s32 x;
    if (func_8003D760() == 0) {
        x = a;
        if (D_80053480 != 0) x -= 0x2000;
        if (((a + b) & 0x1FFF) == 0) D_80053480 = 1;
        else D_80053480 = 0;
        r = 0;
        D_A4500000 = func_80034AE0(x);
        *(s32 *)0xA4500004 = b;
    }
    return r;
}
