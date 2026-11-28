#include "common.h"

/* identical to func_8001C890 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s32 D_800537C0;

/* Message-queue header (same layout documented for func_8001CAC0 in context.h):
 * +0 receive wait list, +4 send wait list, +8 count, +C read index,
 * +10 capacity, +14 entry array. */
typedef struct {
    s32 *receiveWaitList;
    s32 *sendWaitList;
    s32 count;
    s32 readIndex;
    s32 capacity;
    s32 *entries;
} Nw2MessageQueue;

/* Initialize a message queue: both wait lists point at the shared D_800537C0
 * head, count and read index are cleared, and the caller supplies the entry
 * array and capacity. */
void func_80036B60(Nw2MessageQueue *queue, s32 *entries, s32 capacity) {
    queue->receiveWaitList = &D_800537C0;
    queue->sendWaitList = &D_800537C0;
    queue->count = 0;
    queue->readIndex = 0;
    queue->capacity = capacity;
    queue->entries = entries;
}
