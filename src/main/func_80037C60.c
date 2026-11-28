#include "common.h"

/* identical to insertTimer in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct Nw2Timer {struct Nw2Timer *next,*prev; u64 interval,value; void *mq; u32 msg;} Nw2Timer;
extern Nw2Timer *D_800537E0;
u32 __osDisableInt(void);
void __osRestoreInt(u32);
u64 func_80037C60(Nw2Timer *t) {
 Nw2Timer *p; u64 value; u32 mask;
 mask=__osDisableInt();
 p=D_800537E0->next;
 value=t->value;
 while(p!=D_800537E0 && p->value<value) {value-=p->value;p=p->next;}
 t->value=value;
 if(p!=D_800537E0) p->value-=value;
 t->next=p;t->prev=p->prev;p->prev->next=t;p->prev=t;
 __osRestoreInt(mask);
 return value;
}
