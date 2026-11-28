#include "common.h"

typedef struct { s16 a; u8 b[2]; } E4;
void func_80018808(u8 *arg0, E4 *arg1, s16 *arg2, s8 *arg3) {
    s32 i;
    if (arg1 != NULL && arg2 != NULL && *arg3 != 0) {
        do {
            if (*arg2 != 0) {
                arg1->a = *arg2;
                for (i = 0; i < 2; i++) {
                    arg1->b[i] = arg0[i + 1];
                }
                arg3++;
            } else {
                arg1->a = 0;
                arg3++;
            }
            arg2++;
            arg1++;
        } while (*arg3 != 0);
    }
}

typedef struct Msg { struct Msg *next; s32 f4; s16 f8; u16 fA; s32 fC; s32 f10; } Msg;
typedef struct Gl { char pad[0x1C]; s32 f1C; } Gl;
typedef struct Obj { char pad[8]; char *p8; } Obj;
extern Gl *D_80053414;
extern Msg *func_8002E648();
extern void func_8002C4E8();

void func_8002DEF0(Obj *o, s32 a) {
    Msg *m;
    s32 t;
    if (o->p8 != 0) {
        m = func_8002E648();
        if (m != 0) {
            t = D_80053414->f1C + *(s32 *)(o->p8 + 0x88);
            m->f8 = 0x10;
            m->f4 = t;
            if ((a & 0xFF) >= 0x80) a = 0x7F;
            m->fC = a & 0xFF;
            m->next = 0;
            func_8002C4E8(o->p8, 3, m);
        }
    }
}

extern u8 D_8009ED2C, D_8009ED2D, D_8009ED2E, D_8009ED2F, D_8009ED30;
extern u8 D_800A5FB4, D_800A5FB5, D_800A5FB6, D_800A5FB7, D_800A5FB8;
void func_8003C3C0(void) {
    s32 a = *(vu32 *)0xA4600014;
    s32 b = *(vu32 *)0xA4600018;
    s32 c = *(vu32 *)0xA460001C;
    s32 d = *(vu32 *)0xA4600020;
    s32 e = *(vu32 *)0xA4600024;
    s32 f = *(vu32 *)0xA4600028;
    s32 g = *(vu32 *)0xA460002C;
    s32 h = *(vu32 *)0xA4600030;
    D_800A5FB4 = 7;
    D_8009ED2C = 7;
    D_800A5FB5 = a;
    D_800A5FB8 = b;
    D_800A5FB6 = c;
    D_800A5FB7 = d;
    D_8009ED2D = e;
    D_8009ED30 = f;
    D_8009ED2E = g;
    D_8009ED2F = h;
}

typedef struct { s32 f0; s32 f4; s32 f8; char pad[0x58]; u8 f64; } Dev;
extern s32 func_80038BD0();
extern s32 __osContRamWrite();
s32 func_8003E720(Dev *d, u8 v) {
    u8 buf[32];
    s32 i;
    s32 r;
    if (v >= 3) return 5;
    for (i = 31; i >= 0; i--) buf[i] = v;
    r = __osContRamWrite(d->f4, d->f8, 0x500, buf, 0);
    if (r == 2) {
        r = func_80038BD0(d->f4, d, d->f8);
        if (r != 0) return r;
        r = __osContRamWrite(d->f4, d->f8, 0x500, buf, 0);
        if (r == 2) r = 4;
    }
    if (r == 0) d->f64 = v;
    return r;
}
