#include "common.h"

typedef struct P { char p0[0x1C]; s16 f1c; char p1e[2]; s16 f20; } P;
typedef struct Q { char p0[0x20]; u32 f20; } Q;
typedef struct W {
    char p0[0x8C]; u16 f8c; char p8e[0x2E4 - 0x8E]; P *f2e4; char p2e8[0x304 - 0x2E8];
    s8 f304; char p305; u16 f306; s16 f308; s16 f30a; u16 f30c; s16 f30e; Q *f310;
} W;
typedef struct E { char p[0x24]; } E;
extern E D_800AA090[][548];
extern u16 D_8008F99C[][0x224];
extern u16 D_8009FF78[][0x224];

#ifdef TARGET_PC
void func_800EC698(void *arg0, s32 a, s32 b) {
    /* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
    W *w = arg0;
#else
void func_800EC698(W *w, s32 a, s32 b) {
#endif
    u16 *p2, *p3;
    w->f30e = w->f30c;
    if (w->f308 == b) w->f306 = w->f306 + 1;
    else w->f306 = 1;
    w->f304 = a;
    w->f310 = (Q *)&D_800AA090[a][b];
    p2 = (u16 *)((char *)D_8008F99C[a] + 0xD4);
    p3 = (u16 *)((char *)D_8009FF78[a] + 0x18);
    w->f308 = b;
    w->f30a = p2[b];
    w->f30c = p3[b];
    if (w->f310->f20 & 0x8000) w->f8c |= 1;
    else w->f8c &= ~1;
    if (w->f308 == w->f2e4->f1c || w->f308 == w->f2e4->f20) w->f8c |= 2;
    else w->f8c &= ~2;
    if (w->f308 == 0x46 | w->f308 == 0x51) w->f8c |= 4;
    else w->f8c &= ~4;
}
