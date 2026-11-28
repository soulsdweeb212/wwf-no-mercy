#include "common.h"

typedef struct Ev {
    struct Ev *next;
    s32 time;
    s16 type;
    s16 f0A;
    s32 f0C;
    s32 f10;
} Ev;
typedef struct Pl {
    struct Pl *parent;
    s32 pad4;
    void (*cb)(struct Pl *, s32, s32);
    char padC[0xC];
    s16 f18, f1A, f1C, f1E;
    u16 f20, f22, f24;
    s16 f26;
    s16 f28;
    u16 f2A;
    s16 f2C;
    u16 f2E;
    s32 f30, f34, f38;
    Ev *ev;
    s32 f40;
} Pl;
typedef struct Q { char pad[0xD8]; s32 fD8; } Q;
extern u16 D_80053620[];
extern void *D_80053740;
s32 func_80032314(Pl *, s16 *, s16 *, s32, s32, s32);
f32 func_8003296C(f32, s32, s16, u16);
void func_800340C8(Ev *);
void func_80034134(void *, void *);

#define EV(o, T) (*(T *)((char *)ev + (o)))

s32 func_80031D40(Pl *s0, s32 a1, s32 s7, s32 s6, s32 s2) {
    s16 sh18;
    s16 sh1A;
    s32 t;
    s32 old;
    s32 s3;
    Ev *ev;
    Ev *nx;
    Ev *nx2;
    Ev *e0;
    Ev *cur;
    Pl *s5;

    t = s6;
    sh1A = 0;
    sh18 = 0;
    while (s0->ev != 0) {
        cur = s0->ev;
        old = t;
        t = cur->time;
        s3 = t - old;
        if (s7 < s3) {
            break;
        }
        switch (cur->type) {
        case 13:
            ev = s0->ev;
            s5 = s0;
            if (ev->f0A != 0) {
                s0->cb(s0, 8, 0);
            }
            s0->cb(s0, 5, EV(0x18, s32));
            s0->cb(s0, 9, 0);
            s0->f38 = 1;
            s0->f30 = 0;
            s0->f34 = EV(0x14, s32);
            s0->f1A = ((s16)EV(0x10, s16) * (s16)EV(0x10, s16)) >> 15;
            s0->f18 = EV(0x12, u8);
            s0->f20 = D_80053620[EV(0x13, u8)];
            s0->f22 = D_80053620[0x7F - EV(0x13, u8)];
            if (EV(0x14, s32) != 0) {
                s0->f1C = 1;
                s0->f1E = 1;
            } else {
                s0->f1C = (s0->f1A * (s16)D_80053620[s0->f18]) >> 15;
                s0->f1E = (s0->f1A * (s16)D_80053620[0x7F - s0->f18]) >> 15;
            }
            if (s5->parent != 0) {
                s5->parent->cb(s5->parent, 7, ev->f0C);
            }
            break;
        case 11:
        case 12:
        case 16:
            s2 = func_80032314(s0, &sh18, &sh1A, s3, s6, s2);
            if (s0->f30 >= s0->f34) {
                s0->f28 = (s0->f1A * (s16)D_80053620[s0->f18]) >> 15;
                s0->f2E = (s0->f1A * (s16)D_80053620[0x7F - s0->f18]) >> 15;
                s0->f30 = s0->f34;
                s0->f1C = s0->f28;
                s0->f1E = s0->f2E;
            } else {
                s0->f1C = func_8003296C((f32)s0->f1C, s0->f30, s0->f26, s0->f24);
                s0->f1E = func_8003296C((f32)s0->f1E, s0->f30, s0->f2C, s0->f2A);
            }
            if (s0->f1C == 0) {
                s0->f1C = 1;
            }
            if (s0->f1E == 0) {
                s0->f1E = 1;
            }
            if (s0->ev->type == 12) {
                s0->f18 = s0->ev->f0C;
            }
            if (s0->ev->type == 11) {
                s0->f30 = 0;
                s0->f1A = (s0->ev->f0C * s0->ev->f0C) >> 15;
                s0->f34 = s0->ev->f10;
            }
            if (s0->ev->type == 16) {
                s0->f20 = D_80053620[s0->ev->f0C];
                s0->f22 = D_80053620[0x7F - s0->ev->f0C];
            }
            s0->f38 = 1;
            break;
        case 14:
            ev = s0->ev;
            if (ev->f0A != 0) {
                s0->cb(s0, 8, 0);
            }
            s0->cb(s0, 5, ev->f0C);
            s0->cb(s0, 9, 0);
            break;
        case 15:
            s2 = func_80032314(s0, &sh18, &sh1A, s3, s6, s2);
            s0->cb(s0, 4, 0);
            break;
        case 0:
            e0 = s0->ev;
            cur = (Ev *)e0->f0C;
            ((Q *)cur)->fD8 = 0;
            func_80034134(D_80053740, (void *)e0->f0C);
            break;
        default:
            s2 = func_80032314(s0, &sh18, &sh1A, s3, s6, s2);
            s0->cb(s0, s0->ev->type, s0->ev->f0C);
            break;
        }
        nx = s0->ev;
        s7 -= s3;
        sh1A += s3 * 2;
        nx2 = nx->next;
        s0->ev = nx2;
        if (nx2 == 0) {
            s0->f40 = 0;
        }
        func_800340C8(nx);
    }
    s2 = func_80032314(s0, &sh18, &sh1A, s7, s6, s2);
    if (s0->f30 > s0->f34) {
        s0->f30 = s0->f34;
    }
    return s2;
}
