#include "common.h"

/* identical to func_8001CAC0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct { s32 *list; s32 *sendList; s32 count, index, limit; s32 *entries; } Nw2SendQueue;
typedef struct { s32 next, priority; s32 *queue, *threadNext; u16 state; } Nw2Thread;
extern void *D_800537D0;
s32 __osDisableInt(void);
void __osRestoreInt(s32);
void func_8003CDDC(void *);
void *func_8003CF2C(void *);
void func_800376E0(void *);
/* func_80036E00 - name: osSendMesg(queue, msg, wait), the N64 system library's
 *
 * Puts a message into a message queue (a mailbox that threads use to wake each other) and wakes a thread waiting
 * there. Returns 0 when sent.
 *   - Interrupts are turned off meanwhile (__osDisableInt), so nothing can change the queue halfway.
 *   - Queue full: with wait 1 the calling thread sleeps until a receiver makes room; otherwise it returns -1.
 *   - The message goes into the ring of slots after the last one: entries[(index + count) % limit].
 * The game's render hand-offs (func_80003050, func_80003094) use it to wake the render thread func_80003138. */
s32 func_80036E00(Nw2SendQueue *q, s32 msg, s32 wait) {
    s32 state = __osDisableInt();
    while (q->count >= q->limit) {
        if (wait != 1) { __osRestoreInt(state); return -1; }
        ((Nw2Thread *)D_800537D0)->state = 8;
        func_8003CDDC(&q->sendList);
    }
    q->entries[(q->index + q->count) % q->limit] = msg;
    q->count++;
    if (*q->list != 0) func_800376E0(func_8003CF2C(q));
    __osRestoreInt(state);
    return 0;
}
