#include "common.h"

typedef struct { u32 z0; u32 z1; u64 b; u64 c; u32 dh; u32 dl; } T37920;
typedef struct N37920 { struct N37920 *next; char pad[0xC]; u64 t; } N37920;
extern N37920 *D_800537E0;
extern u32 __osTimerCounter;
s32 __osDisableInt(u32, u32);
void __osRestoreInt(s32);
void __osSetTimerIntr(u64);
void func_80037C60(T37920 *);
u32 osGetCount(N37920 *);

s32 func_80037920(T37920 *p, u64 a2, u64 a4, u32 hi, u32 lo) {
    N37920 *n;
    s32 s;
    u32 now;

    p->z0 = 0;
    p->z1 = 0;
    p->c = a2;
    p->b = a4;
    if (a2 == 0) {
        p->c = a4;
        p->dh = hi;
    } else {
        p->dh = hi;
    }
    p->dl = lo;
    s = __osDisableInt(hi, lo);
    if (D_800537E0->next != D_800537E0) {
        n = D_800537E0->next;
        now = osGetCount(n) - __osTimerCounter;
        n->t = (n->t > now) ? n->t - now : 1;
    }
    func_80037C60(p);
    __osSetTimerIntr(D_800537E0->next->t);
    __osRestoreInt(s);
    return 0;
}
