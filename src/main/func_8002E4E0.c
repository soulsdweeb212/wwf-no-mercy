#include "common.h"

/* identical to writeAudioStreamBuffer in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct { u8 pad0[8]; s32 (*refill)(void*); u8 padC[4]; s32 fillLimit; } Node;
typedef struct { Node *head; u8 pad4[0x18]; s32 writePos; s32 cursor; u8 pad24[0x20]; s32 chunkSize; s32 srcAddr; } Ctx;
extern Ctx *D_80053414;
void func_8002E68C(void);
s32 func_8002E724(s32);
s32 *func_8002E7D0(s32,s32*);
/* Writes `arg3` audio samples from arg2 into the stream buffer at arg0,
 * refilling DMA nodes whose fill limit is below the requested length and
 * copying in chunkSize pieces via func_8002E7D0. Stores the number of samples
 * written into *arg1 and returns the advanced destination cursor. */
s32 *func_8002E4E0(s32 *arg0,s32 *arg1,s32 *arg2,s32 arg3){
  Node *node,*head; s32 len; s32 *dst,*src; s32 chunk;
  head=D_80053414->head; len=arg3; dst=arg0; src=arg2;
  if(head==NULL){ *arg1=0; } else {
    node=head;
    while(node->fillLimit-D_80053414->cursor<len){ D_80053414->writePos=node->fillLimit&~0xF; node->fillLimit+=func_8002E724(node->refill(node)); }
    D_80053414->writePos&=~0xF;
    while(len>0){ chunk=D_80053414->chunkSize; if(len<chunk) chunk=len; D_80053414->srcAddr=(s32)src; dst=func_8002E7D0(D_80053414->cursor,dst); len-=chunk; src+=chunk; D_80053414->cursor+=chunk; }
    {s32 *end=dst; *arg1=(s32)(end-arg0)>>1; func_8002E68C(); return end;}
  }
  return dst;
}
