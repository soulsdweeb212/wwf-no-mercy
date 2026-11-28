#include "common.h"

typedef struct Obj Obj;
struct Obj {
    s32 pad0;
    s32 pad4;
    Obj *next;
    s32 c;
    s16 pad10;
    s16 pad12;
    s16 f14;
    u16 f16;
    u16 f18;
    u16 f1A;
    char pad1C[0x6C];
    s32 f88;
};
typedef struct { s32 f0; s32 f4; s16 f8; s16 pad; s32 fC; s32 f10; } Msg;
typedef struct { s16 a; u16 b; u8 c; } In;
typedef struct { char pad[0x1C]; s32 f1C; } G;
extern G *D_80053414;
extern void func_8002C4E8();
extern s32 func_8002DE18();
extern Msg *func_8002E648();

s32 func_8002DD00(Obj *a, In *in) {
    Obj *sp = 0;
    Msg *m;
    s32 r;
    s32 t;
    s32 u;

    a->f16 = in->a;
    a->f1A = in->c;
    a->c = 0;
    a->f18 = in->b;
    a->f14 = 0;
    a->next = 0;
    r = func_8002DE18(&sp, in->a);
    if (sp != 0) {
        if (r != 0) {
            sp->f88 = 0x228;
            sp->next->next = 0;
            sp->next = a;
            a->next = sp;
            m = func_8002E648(sp);
            t = D_80053414->f1C;
            m->f8 = 0xB;
            m->fC = 0;
            m->f10 = 0x170;
            m->f4 = t;
            func_8002C4E8(a->next, 3, m);
            m = func_8002E648();
            if (m != 0) {
                u = D_80053414->f1C + sp->f88;
                m->f8 = 0xF;
                m->f0 = 0;
                m->f4 = u;
                func_8002C4E8(a->next, 3, m);
            }
        } else {
            sp->f88 = 0;
            sp->next = a;
            a->next = sp;
        }
    }
    return sp != 0;
}
