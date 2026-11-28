#include "common.h"

/* identical to func_8001D4E4 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void func_8001B090(void *,void *);
/* Builds a scale matrix (diagonal arg1/arg2/arg3, 1 for w) and converts it to
 * fixed point at arg0. */
void buildScaleMatrixFixed(void *arg0,f32 arg1,f32 arg2,f32 arg3);
void func_800329F0(void *,void *,void *,s32);
s32 func_80033B90(s32,s32,s32,s32,s32);
void func_80031120(void);void func_80031900(void);void func_8001F200(void);void func_8001F3EC(void);
/* Initializes the two-buffer audio object arg0 with its callbacks, allocates its
 * two 32-byte work buffers from arg2 and seeds its state. */
void func_80030EE4(u8 *arg0,s32 (*arg1)(void *),s32 arg2) {
 func_800329F0(arg0,func_80031120,func_80031900,0);
 *(s32*)(arg0+0x14)=func_80033B90(0,0,arg2,1,32);
 *(s32*)(arg0+0x18)=func_80033B90(0,0,arg2,1,32);
 *(s32*)(arg0+0x30)=arg1(arg0+0x34);
 *(s32*)(arg0+0x3C)=0;*(s32*)(arg0+0x40)=1;*(s32*)(arg0+0x44)=0;
}
/* Initializes the single-buffer audio object arg0 with its callbacks and one
 * 32-byte work buffer from arg1, and resets its state fields. */
u32 func_8001CE80(u32);
/* Emits a four-word audio command block for arg0 into arg2 and clears its +0x2C
 * field, returning the advanced cursor. */
