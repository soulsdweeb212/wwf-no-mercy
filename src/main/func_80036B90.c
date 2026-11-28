#include "common.h"

/* identical to func_80026E60 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct { s32 *list; s32 *sendList; s32 count, index, limit; s32 *entries; } Nw2SendQueue;
typedef struct { s32 next, priority; s32 *queue, *threadNext; u16 state; } Nw2Thread;
extern void *D_800537D0;
s32 __osDisableInt(void);
void __osRestoreInt(s32);
void func_8003CDDC(void *);
void *func_8003CF2C(void *);
void func_800376E0(void *);
/* Send a message to the queue with interrupt protection: when the queue is full
 * either fail (wait != 1) or block the running thread (state 8) and yield its
 * send list until space frees up; otherwise append the message at the tail
 * (index = (index + limit - 1) % limit) and wake a waiting receiver. Returns 0
 * on success, -1 when non-blocking and full. */
s32 func_80036B90(Nw2SendQueue *q, s32 msg, s32 wait) {
    s32 state = __osDisableInt();
    while (q->count >= q->limit) {
        if (wait != 1) { __osRestoreInt(state); return -1; }
        ((Nw2Thread *)D_800537D0)->state = 8;
        func_8003CDDC(&q->sendList);
    }
    q->index = (q->index + q->limit - 1) % q->limit;
    q->entries[q->index] = msg;
    q->count++;
    if (*q->list != 0) func_800376E0(func_8003CF2C(q));
    __osRestoreInt(state);
    return 0;
}
