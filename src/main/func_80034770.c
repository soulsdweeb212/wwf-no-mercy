#include "common.h"

/* identical to initializeControllers in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_800A10E4;
extern u8 D_800A8758;
extern s32 D_80053750, D_8009ECD0, D_800A875C, D_800AA050;
void func_80036B60(void *, void *, s32);
s32 func_80036CD0(void *, void *, s32);
void func_8003490C(s32, s32);
void func_800349C0(s32);
s32 func_80037290(s32, void *);
u64 func_80037890(void);
void func_80037920(void *, u64, u64, void *, void *);
void func_80037340(void);
/* One-time controller subsystem init: waits out a boot delay, resets the
 * controller message queue, sets up polling, and stores the passed setup. */
s32 func_80034770(void *arg0, s32 arg1, s32 arg2) {
 u8 sp20[0x20]; u8 sp40[0x18]; u8 sp58[8]; s32 result;
 u64 t;
 if(D_80053750) return 0;
 D_80053750=1;
 t=func_80037890();
 if(t < 0x165A0BCULL) {
 func_80036B60(sp40,sp58,1);
 func_80037920(sp20,0x165A0BCULL-t,0,sp40,sp58);
 func_80036CD0(sp40,sp58,1);
 }
 D_800A10E4=4;
 func_800349C0(0);
 func_80037290(1,&D_8009ECD0);
 func_80036CD0(arg0,sp58,1);
 result=func_80037290(0,&D_8009ECD0);
 func_80036CD0(arg0,sp58,1);
 func_8003490C(arg1,arg2);
 D_800A8758=0;
 func_80037340();
 func_80036B60(&D_800AA050,&D_800A875C,1);
 return result;
}
