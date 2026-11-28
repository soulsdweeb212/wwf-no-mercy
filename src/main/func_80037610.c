#include "common.h"

/* identical to func_8001CC50 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct Obj {
    s32 f0;
    s32 f4;
    s32 f8;
    s16 fC;
    s16 fE;
    u16 f10;
} Obj;

extern Obj *D_800537C8;
extern Obj *D_800537D0;
extern s32 __osDisableInt(void);
extern void __osRestoreInt(s32);
extern void func_80037800(s32, void *);
extern void func_8003CEE4(s32, void *);
extern void func_8003CDDC(void *);

/* Sets a thread's priority (arg0==NULL means the current thread). If it changed,
 * re-queues the thread on its wait queue (unless current or state 1) and
 * preempts the current thread when the runnable queue now outranks it. Runs
 * with interrupts disabled. */
void func_80037610(Obj *arg0, s32 arg1) {
    s32 s1 = arg1;
    Obj *s0 = arg0;
    s32 s2 = __osDisableInt();

    if (s0 == NULL)
        s0 = D_800537D0;
    if (s0->f4 != s1) {
        s0->f4 = s1;
        if (s0 != D_800537D0 && s0->f10 != 1) {
            func_80037800(s0->f8, s0);
            func_8003CEE4(s0->f8, s0);
        }
        if (D_800537D0->f4 < D_800537C8->f4) {
            D_800537D0->f10 = 2;
            func_8003CDDC(&D_800537C8);
        }
    }
    __osRestoreInt(s2);
}
