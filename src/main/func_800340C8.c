#include "common.h"

/* identical to func_8002E674 (matched), with its names changed by decompdecomp */
typedef struct Msg { struct Msg *next; s32 f4; s16 f8; u16 fA; s32 fC; s32 f10; } Msg;
typedef struct Gl { char pad[0x1C]; s32 f1C; char pad2[0x0C]; Msg *free; } Gl;
typedef struct Obj { char pad[8]; char *p8; char pad2[0x12]; u16 f1A; } Obj;
extern Gl *D_80053740;
extern Msg *func_8002E648();
extern s32 func_8002E774();
extern void func_8002C4E8();

void func_800340C8(Msg *m) {
    m->next = D_80053740->free;
    D_80053740->free = m;
}

void func_8002E1F0(Obj *o) {
    Msg *m;
    if (o->p8 != 0) {
        m = func_8002E648();
        if (m != 0) {
            m->f8 = 0xF;
            m->next = 0;
            m->f4 = D_80053740->f1C + *(s32 *)(o->p8 + 0x88);
            func_8002C4E8(o->p8, 3, m);
        }
    }
}

void func_8002E160(Obj *o, s32 a) {
    Msg *m;
    if (o->p8 != 0) {
        m = func_8002E648();
        if (m != 0) {
            m->f8 = 0xE;
            m->fC = a;
            m->next = 0;
            m->f4 = D_80053740->f1C + *(s32 *)(o->p8 + 0x88);
            m->fA = o->f1A;
            func_8002C4E8(o->p8, 3, m);
        }
    }
}

void func_8002E0B0(Obj *o, s16 a, s32 b) {
    Msg *m;
    s32 t;
    if (o->p8 != 0) {
        m = func_8002E648();
        if (m != 0) {
            m->f8 = 0xB;
            m->fC = a;
            t = D_80053740->f1C + *(s32 *)(o->p8 + 0x88);
            m->f4 = t;
            m->f10 = func_8002E774(b, t);
            m->next = 0;
            func_8002C4E8(o->p8, 3, m);
        }
    }
}
