#include "common.h"

/* identical to func_80014340 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct{u8 type;s32 value;}Msg;
void func_800160E8(s32,s32,s32);void func_80015EF8(void*,void*,s32);
extern s32 D_80060504,D_80060508,D_8006050C;extern u8 *D_80060510;
extern s32 D_8008D2B0,D_8008D2B4;
extern u32 D_800604C8;extern u8 *D_800604D0;
/* Dispatch a queued audio message: type 0 starts, type 1 stops the voice. */
void func_80014418(Msg *p);
/* Enqueue an 8-byte message into the ring buffer; return 1 on success, 0 if full. */
s32 func_80027F38(void *arg0);
/* When arg0 is zero, queue a type-2 message carrying the current sequence value,
 * then latch arg0 into D_8008D2B0 if the enqueue succeeded. */
void func_80027C44(s32 arg0){Msg msg;s32 r=1;if(arg0==0){msg.type=2;msg.value=D_8008D2B4;D_8008D2B4=msg.value;r=func_80027F38(&msg);}if(r)D_8008D2B0=arg0;}
/* On every voice record whose key (+0x60) matches arg0, set +0xD0 to arg1 and mark
 * +0xDE = 255; return the number of records updated. */
