#include "common.h"

typedef struct Tm {
    struct Tm *next;
    struct Tm *prev;
    u64 interval;
    u64 value;
    void *queue;
    s32 msg;
} Tm;
extern Tm *D_800537E0;
extern u32 __osTimerCounter;
u32 osGetCount();
void __osSetCompare(s32);
void __osSetTimerIntr(u64, u64);
void func_80037C60(Tm *);
void func_80036E00(void *, s32, s32);

void func_80037AA4(void) {
    Tm *t;
    u32 now;
    u64 elapsed;

    if (D_800537E0->next != D_800537E0) {
        for (;;) {
            t = D_800537E0->next;
            if (t == D_800537E0) {
                __osSetCompare(0);
                __osTimerCounter = 0;
                return;
            }
            now = osGetCount();
            elapsed = now - __osTimerCounter;
            __osTimerCounter = now;
            if (t->value > elapsed) {
                t->value -= elapsed;
                __osSetTimerIntr(t->value, elapsed);
                return;
            }
            t->prev->next = t->next;
            t->next->prev = t->prev;
            t->next = NULL;
            t->prev = NULL;
            if (t->queue != NULL) {
                func_80036E00(t->queue, t->msg, 0);
            }
            if (t->interval != 0) {
                t->value = t->interval;
                func_80037C60(t);
            }
        }
    }
}
