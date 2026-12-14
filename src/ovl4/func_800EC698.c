#include "common.h"

typedef struct P { char p0[0x1C]; s16 f1c; char p1e[2]; s16 f20; } P;
typedef struct Q { char p0[0x20]; u32 f20; } Q;
typedef struct W {
    char p0[0x8C]; u16 f8c; char p8e[0x2E4 - 0x8E]; SLOT_OF(P) f2e4; char p2e8[0x304 - 0x2E8];
    s8 f304; char p305; u16 f306; s16 f308; s16 f30a; u16 f30c; s16 f30e; SLOT_OF(Q) f310;
} W;
typedef struct E { char p[0x24]; } E;
#ifdef TARGET_PC
/* PC: D_800AA090 is inside the object at D_800AA050. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800AA050[];
#define D_800AA090 ((E (*)[548])(D_800AA050 + 0x40))
#else
extern E D_800AA090[][548];
#endif
#ifdef TARGET_PC
/* PC: D_8008F99C names an address before the object at D_8008FA70, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8008FA70[];
#define D_8008F99C ((u16 (*)[0x224])((uptr)D_8008FA70 - 0xD4))
#else
extern u16 D_8008F99C[][0x224];
#endif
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
    w->f310 = PTR_SLOT((Q *)&D_800AA090[a][b]);
    p2 = (u16 *)((char *)D_8008F99C[a] + 0xD4);
    p3 = (u16 *)((char *)D_8009FF78[a] + 0x18);
    w->f308 = b;
    w->f30a = p2[b];
    w->f30c = p3[b];
    if (SLOT_PTR(Q, w->f310)->f20 & 0x8000) w->f8c |= 1;
    else w->f8c &= ~1;
    if (w->f308 == SLOT_PTR(P, w->f2e4)->f1c || w->f308 == SLOT_PTR(P, w->f2e4)->f20) w->f8c |= 2;
    else w->f8c &= ~2;
    if (w->f308 == 0x46 | w->f308 == 0x51) w->f8c |= 4;
    else w->f8c &= ~4;
}
