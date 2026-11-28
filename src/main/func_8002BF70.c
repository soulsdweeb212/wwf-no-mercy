#include "common.h"

typedef struct Ev {
    struct Ev *next;
    s32 time;
    s16 type;
    s16 unkA;
    union { s32 i; f32 f; struct Obj *p; } unkC;
    union { s32 i; struct { s16 h; u8 b2; u8 b3; } s; } unk10;
    s32 unk14;
    s32 unk18;
} Ev;
typedef struct Obj { char pad0[0x88]; s32 unk88; } Obj;
typedef struct Trk {
    char pad0[0x44];
    f32 unk44;
    s32 unk48;
    char pad4C[0xC];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    u16 unk60;
    u16 unk62;
    u16 unk64;
    s16 unk66;
    s16 unk68;
    u16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    Ev *unk7C;
    s32 unk80;
    s32 unk84;
} Trk;
extern s16 D_80053300[];
s32 func_8002C58C(Trk *, s16 *, s16 *, s32, s32);
void func_8002C4E8(Trk *, s32, s32);
s16 func_8002C8EC(s32, s32, s32, s32);
void func_8002CD88(Trk *, s32, s32);
void func_8002E674(Ev *);
void func_8002E6EC(Obj *);

s32 func_8002BF70(Trk *trk, s32 time, s32 ret) {
    Ev *e;
    s32 old;
    s32 left;
    s16 sp18, sp1A;
    s32 d;
    s32 now;
    Trk *s;
    Ev *x;

    now = time;
    s = trk;
    left = 0xB8;
    sp1A = 0;
    sp18 = 0;
    while (s->unk7C != NULL) {
        e = s->unk7C;
        old = now;
        now = e->time;
        d = (now - old + 0x5C) / 0xB8 * 0xB8;
        if (d == 0) now = old;
        if (left < d) break;
        switch (e->type) {
        case 13: {
            Ev *n = s->unk7C;
            if (n->unkA != 0) s->unk48 = 1;
            func_8002CD88(s, 5, n->unk18);
            s->unk84 = 1;
            s->unk78 = 1;
            s->unk70 = 0;
            s->unk74 = (n->unk14 + 0x5C) / 0xB8 * 0xB8;
            s->unk5A = (n->unk10.s.h * n->unk10.s.h) >> 15;
            s->unk58 = n->unk10.s.b2;
            s->unk60 = D_80053300[n->unk10.s.b3];
            s->unk62 = D_80053300[0x7F - n->unk10.s.b3];
            if (n->unk14 != 0) {
                s->unk5C = 1;
                s->unk5E = 1;
            } else {
                s->unk5C = (s->unk5A * D_80053300[s->unk58]) >> 15;
                s->unk5E = (s->unk5A * D_80053300[0x7F - s->unk58]) >> 15;
            }
            s->unk44 = n->unkC.f;
            break;
        }
        case 11:
        case 12:
        case 16:
            ret = func_8002C58C(s, &sp18, &sp1A, d, ret);
            if (s->unk70 >= s->unk74) {
                s->unk68 = (s->unk5A * D_80053300[s->unk58]) >> 15;
                s->unk6E = (s->unk5A * D_80053300[0x7F - s->unk58]) >> 15;
                s->unk70 = s->unk74;
                s->unk5C = s->unk68;
                s->unk5E = s->unk6E;
            } else {
                s->unk5C = func_8002C8EC(s->unk5C, s->unk70, s->unk66, s->unk64);
                s->unk5E = func_8002C8EC(s->unk5E, s->unk70, s->unk6C, s->unk6A);
            }
            if (s->unk5C == 0) s->unk5C = 1;
            if (s->unk5E == 0) s->unk5E = 1;
            if (s->unk7C->type == 12) s->unk58 = s->unk7C->unkC.i;
            if (s->unk7C->type == 11) {
                s->unk70 = 0;
                s->unk5A = (s->unk7C->unkC.i * s->unk7C->unkC.i) >> 15;
                s->unk74 = (s->unk7C->unk10.i + 0x5C) / 0xB8 * 0xB8;
            }
            if (s->unk7C->type == 16) {
                s->unk60 = D_80053300[s->unk7C->unkC.i];
                s->unk62 = D_80053300[0x7F - s->unk7C->unkC.i];
            }
            s->unk78 = 1;
            break;
        case 14: {
            Ev *n = s->unk7C;
            if (n->unkA != 0) s->unk48 = 1;
            func_8002CD88(s, 5, n->unkC.i);
            s->unk84 = 1;
            break;
        }
        case 15:
            ret = func_8002C58C(s, &sp18, &sp1A, d, ret);
            func_8002C4E8(s, 4, 0);
            break;
        case 0: {
            Ev *n = s->unk7C;
            n->unkC.p->unk88 = 0;
            func_8002E6EC(n->unkC.p);
            break;
        }
        case 7:
            ret = func_8002C58C(s, &sp18, &sp1A, d, ret);
            s->unk44 = s->unk7C->unkC.f;
            break;
        case 8:
            ret = func_8002C58C(s, &sp18, &sp1A, d, ret);
            s->unk48 = 1;
            break;
        case 5:
            ret = func_8002C58C(s, &sp18, &sp1A, d, ret);
            func_8002CD88(s, 5, s->unk7C->unkC.i);
            break;
        default:
            ret = func_8002C58C(s, &sp18, &sp1A, d, ret);
            func_8002C4E8(s, s->unk7C->type, s->unk7C->unkC.i);
            break;
        }
        x = s->unk7C;
        left -= d;
        sp1A += d * 2;
        if ((s->unk7C = x->next) == NULL) s->unk80 = 0;
        func_8002E674(x);
    }
    ret = func_8002C58C(s, &sp18, &sp1A, left, ret);
    if (s->unk70 > s->unk74) s->unk70 = s->unk74;
    return ret;
}
