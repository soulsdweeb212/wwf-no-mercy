#include "common.h"

typedef struct { s16 a; u8 b[2]; } E4;
void func_80018808(u8 *arg0, E4 *arg1, s16 *arg2, s8 *arg3) {
    s32 i;
    u8 *p;
    if (arg1 != NULL) {
        if (arg2 != NULL) {
            if (*arg3 != 0) {
                do {
                    if (*arg2 != 0) {
                        arg1->a = *arg2;
                        p = (u8 *)arg1;
                        for (i = 0; i < 2; i++) {
                            p[i + 2] = arg0[i + 1];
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
            if ((u32)(a & 0xFF) >= 0x80) a = 0x7F;
            m->fC = a & 0xFF;
            m->next = 0;
            func_8002C4E8(o->p8, 3, m);
        }
    }
}
