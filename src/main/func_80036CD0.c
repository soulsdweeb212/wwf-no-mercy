#include "common.h"

/* identical to func_8001C990 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct {
    s32 f0;
    s32 *list;
    s32 count;
    s32 index;
    s32 limit;
    s32 *entries;
} Nw2MsgQueue;

typedef struct {
    s32 next;
    s32 priority;
    s32 *queue;
    s32 *threadNext;
    u16 state;
} Nw2Thread;

extern void *D_800537D0;
s32 __osDisableInt(void);
void __osRestoreInt(s32);
void func_8003CDDC(void *);
void *func_8003CF2C(s32 **);
void func_800376E0(void *);

s32 func_80036CD0(Nw2MsgQueue *q, s32 *msg, s32 wait) {
    s32 state = __osDisableInt();

    while (q->count == 0) {
        if (wait == 0) {
            __osRestoreInt(state);
            return -1;
        }
        ((Nw2Thread *)D_800537D0)->state = 8;
        func_8003CDDC(q);
    }
    if (msg != NULL) {
        *msg = q->entries[q->index];
    }
    q->index = (q->index + 1) % q->limit;
    q->count--;
    if (*q->list != 0) {
        func_800376E0(func_8003CF2C(&q->list));
    }
    __osRestoreInt(state);
    return 0;
}
