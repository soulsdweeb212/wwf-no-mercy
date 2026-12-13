#include "common.h"

typedef struct E34_80010688 { u8 p0[2]; s8 a; s8 b; u8 p1[2]; u8 c; u8 p2[0xD]; s32 d; u8 pad[0x1C]; } E34;
typedef struct { u8 p0[0xC]; s32 c; s32 s10; s32 *q; u8 p1[2]; u8 e; } O;
typedef struct { s32 f0; u8 p[0x28]; s16 g; s16 h; s32 j; s32 i; } Q;
typedef struct O2_80010688 { u8 p0[0xC]; s32 c; s32 s10; Q *q; u8 p1[2]; u8 e; } O2;
int func_80001684(void *, s8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CAA8 */
void func_8000CAA8(void *);
#endif
void func_80010034(void *);
void func_8000093C(void *);

void func_8001062C(O *o, E34 *e, s32 a2, s16 i);

void func_80010688(O2 *o, E34 *e, s32 a2, s16 i) {
    E34 *t = (E34 *)(i * 0x34 + (s32)e);
    Q *q;
    o->e = t->c;
    o->c = t->d;
    func_80001684(o, t->a);
    q = o->q;
    q->f0 = 1;
    q->g = (s8)(u8)t->a;
    q->h = (s8)t->b;
    q->j = t->d;
    q->i = a2;
}


