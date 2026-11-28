#include "common.h"

/* identical to startThread in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct ThreadCD20 { struct ThreadCD20 *next; s32 priority; struct ThreadCD20 **queue; struct ThreadCD20 *tlnext; u16 state; } ThreadCD20;
extern ThreadCD20 *D_800537C8, *D_800537D0;
s32 __osDisableInt(void);
void __osRestoreInt(s32);
void func_8003CEE4(ThreadCD20 **, ThreadCD20 *);
ThreadCD20 *func_8003CF2C(ThreadCD20 **);
void func_8003CF44(void);
void func_8003CDDC(ThreadCD20 **);
/* Makes `thread` runnable: interrupts off, then depending on its state it is
 * queued on the runnable list (state 2) or moved off its wait queue (state 8).
 * Finally it either starts the scheduler (no current thread) or preempts the
 * current thread when `thread` has higher priority. */
void func_800376E0(ThreadCD20 *thread) {
 s32 mask=__osDisableInt();
 switch(thread->state) {
 case 8: thread->state=2; func_8003CEE4(&D_800537C8,thread); break;
 case 1:
 if(thread->queue==NULL || thread->queue==&D_800537C8) { thread->state=2; func_8003CEE4(&D_800537C8,thread); }
 else {thread->state=8;func_8003CEE4(thread->queue,thread);func_8003CEE4(&D_800537C8,func_8003CF2C(thread->queue));}
 break;
 }
 if(D_800537D0==NULL) func_8003CF44();
 else if(D_800537D0->priority<D_800537C8->priority) {D_800537D0->state=2;func_8003CDDC(&D_800537C8);}
 __osRestoreInt(mask);
}
